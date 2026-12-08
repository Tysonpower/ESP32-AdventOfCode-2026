#include <Arduino.h>
#include <string.h>
#include <WiFi.h>
#include <DNSServer.h>
#include <ESPAsyncWebServer.h>
#include <esp_system.h>
#include <esp_chip_info.h>
#include <esp_mac.h>
#include <esp_timer.h>
#include <esp_freertos_hooks.h>
#include "AsyncTaskRunner.h"
#include "Puzzle.h"
#include "webui.h"

namespace {
constexpr char AP_SSID[] = "AdventOfCode";
const IPAddress AP_IP(192, 168, 4, 1);
constexpr uint8_t DNS_PORT = 53;
AsyncWebServer server(80);
DNSServer dnsServer;
TaskHandle_t dnsTaskHandle = nullptr;
AsyncTaskRunner taskRunner;
volatile uint32_t idleTicks[2] = {0, 0};
uint32_t idleBaseline[2] = {1, 1};
uint8_t cpuLoad[2] = {0, 0};
uint32_t lastCpuSample = 0;
uint32_t idleCalibration[2] = {1, 1};
bool idleHook() {
  const int core = xPortGetCoreID();
  if (core >= 0 && core < 2) ++idleTicks[core];
  return true;
}

void dnsTask(void *) {
  for (;;) {
    dnsServer.processNextRequest();
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}

void updateCpuLoad() {
  const uint32_t now = millis();
  if (now - lastCpuSample < 1000) return;
  const uint32_t elapsed = now - lastCpuSample;
  lastCpuSample = now;
  for (int core = 0; core < 2; ++core) {
    const uint32_t current = idleTicks[core];
    const uint32_t delta = current - idleBaseline[core];
    idleBaseline[core] = current;
    // The idle-loop rate is calibrated during startup with the network stack active.
    // This yields a useful relative utilization estimate without enabling IDF run-time stats.
    const uint32_t baselinePerSecond = idleCalibration[core];
    const uint32_t expected = (baselinePerSecond * elapsed) / 1000;
    cpuLoad[core] = expected == 0 ? 0 : (uint8_t)min<uint32_t>(100, 100 - min<uint32_t>(100, (delta * 100) / expected));
  }
}

String macFor(esp_mac_type_t type) {
  uint8_t mac[6] = {0};
  if (esp_read_mac(mac, type) != ESP_OK) return "unavailable";
  char out[18];
  snprintf(out, sizeof(out), "%02X:%02X:%02X:%02X:%02X:%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  return String(out);
}

String chipModel() {
  esp_chip_info_t info{};
  esp_chip_info(&info);
  return String(ESP.getChipModel()) + " rev " + String(info.revision);
}

String systemInfo() {
  const uint64_t flashBytes = ESP.getFlashChipSize();
  const uint64_t sketchBytes = ESP.getSketchSize();
  String text;
  text.reserve(800);
  text += "Advent of Code · System Info\n";
  text += "────────────────────────────\n";
  text += "Board          : ESP32-S3 DevKitC-1 (generic target)\n";
  text += "Chip           : " + chipModel() + "\n";
  text += "Cores          : 2\n";
  text += "CPU frequency  : " + String(ESP.getCpuFreqMHz()) + " MHz\n";
  char chipId[17];
  snprintf(chipId, sizeof(chipId), "%llX", (unsigned long long)ESP.getEfuseMac());
  text += "Chip ID        : " + String(chipId) + "\n";
  text += "eFuse MAC      : " + macFor(ESP_MAC_WIFI_STA) + "\n";
  text += "AP MAC         : " + macFor(ESP_MAC_WIFI_SOFTAP) + "\n";
  text += "AP SSID        : " + String(AP_SSID) + " (open)\n";
  text += "AP address     : " + WiFi.softAPIP().toString() + "\n";
  text += "Free heap      : " + String(ESP.getFreeHeap()) + " bytes\n";
  text += "Total heap     : " + String(ESP.getHeapSize()) + " bytes\n";
  text += "Largest block  : " + String(ESP.getMaxAllocHeap()) + " bytes\n";
  text += "PSRAM          : " + String(ESP.getPsramSize()) + " bytes total, " + String(ESP.getFreePsram()) + " free\n";
  text += "Flash          : " + String((uint32_t)(flashBytes / 1024)) + " KB\n";
  text += "Firmware       : " + String((uint32_t)(sketchBytes / 1024)) + " KB\n";
  text += "Uptime         : " + String(millis() / 1000) + " seconds\n";
  text += "FreeRTOS       : " + String(configTICK_RATE_HZ) + " ticks/s\n";
  return text;
}

void sendStatus(AsyncWebServerRequest *request) {
  updateCpuLoad();
  const uint32_t freeHeap = ESP.getFreeHeap();
  const uint32_t totalHeap = ESP.getHeapSize();
  const uint8_t used = totalHeap == 0 ? 0 : (uint8_t)(100 - (freeHeap * 100ULL / totalHeap));
  const uint32_t flashUsed = ESP.getSketchSize();
  const uint32_t flashTotal = ESP.getFlashChipSize();
  const uint8_t flashUsedPercent = flashTotal == 0 ? 0 : (uint8_t)min<uint64_t>(100, flashUsed * 100ULL / flashTotal);
  String json = "{\"ip\":\"" + WiFi.softAPIP().toString() + "\",\"clients\":" + String(WiFi.softAPgetStationNum()) +
      ",\"freeHeapKB\":" + String(freeHeap / 1024) + ",\"totalHeapKB\":" + String(totalHeap / 1024) +
      ",\"usedHeapKB\":" + String((totalHeap - freeHeap) / 1024) + ",\"heapUsedPercent\":" + String(used) +
      ",\"flashUsedKB\":" + String(flashUsed / 1024) + ",\"flashTotalKB\":" + String(flashTotal / 1024) +
      ",\"flashUsedPercent\":" + String(flashUsedPercent) +
      ",\"cpu0\":" + String(cpuLoad[0]) + ",\"cpu1\":" + String(cpuLoad[1]) + "}";
  request->send(200, "application/json; charset=utf-8", json);
}

String jsonQuote(const String &value) {
  String escaped;
  escaped.reserve(value.length() + 8);
  for (size_t i = 0; i < value.length(); ++i) {
    const char c = value[i];
    if (c == '\\' || c == '"') { escaped += '\\'; escaped += c; }
    else if (c == '\n') escaped += "\\n";
    else if (c == '\r') escaped += "\\r";
    else if (c == '\t') escaped += "\\t";
    else escaped += c;
  }
  return "\"" + escaped + "\"";
}

bool resolveTask(const String &command, AsyncTaskFunction &function, const void *&context, String &input) {
  size_t puzzleCount = 0;
  const Puzzle *const *puzzles = getPuzzles(puzzleCount);
  for (size_t i = 0; i < puzzleCount; ++i) {
    const PuzzlePart *parts[] = {&puzzles[i]->part1, &puzzles[i]->part2};
    for (const PuzzlePart *part : parts) {
      if (command == part->id) {
        function = part->task;
        context = puzzles[i];
        input = part->inputData;
        return function != nullptr;
      }
    }
  }
  return false;
}

void sendPuzzles(AsyncWebServerRequest *request) {
  size_t count = 0;
  const Puzzle *const *puzzles = getPuzzles(count);
  String json = "[";
  for (size_t i = 0; i < count; ++i) {
    if (i) json += ",";
    json += "{\"id\":" + jsonQuote(puzzles[i]->id()) + ",\"title\":" + jsonQuote(puzzles[i]->title()) +
      ",\"parts\":[";
    const PuzzlePart *parts[] = {&puzzles[i]->part1, &puzzles[i]->part2};
    for (uint8_t index = 0; index < 2; ++index) {
      const PuzzlePart &part = *parts[index];
      if (index) json += ",";
      json += "{\"id\":" + jsonQuote(part.id) + ",\"title\":" + jsonQuote(part.title) +
        ",\"description\":" + jsonQuote(part.description) + ",\"runnable\":" + (part.task ? "true" : "false") + "}";
    }
    json += "]}";
  }
  json += "]";
  request->send(200, "application/json; charset=utf-8", json);
}

void sendTaskResult(AsyncWebServerRequest *request, const AsyncTaskResult &result) {
  if (!result.found) {
    request->send(404, "application/json", "{\"error\":\"job not found\"}");
  } else if (result.pending) {
    request->send(200, "application/json; charset=utf-8", "{\"pending\":true,\"output\":" + jsonQuote(result.output) + "}");
  } else {
    request->send(200, "application/json; charset=utf-8", "{\"pending\":false,\"output\":" + jsonQuote(result.output) +
      ",\"durationMs\":" + String(result.durationMs) + "}");
  }
}

void redirectToPortal(AsyncWebServerRequest *request) {
  request->redirect(String("http://") + AP_IP.toString() + "/");
}

void setupRoutes() {
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send_P(200, "text/html; charset=utf-8", INDEX_HTML);
  });
  server.on("/api/status", HTTP_GET, sendStatus);
  server.on("/api/puzzles", HTTP_GET, sendPuzzles);
  server.on("/api/puzzle-input", HTTP_GET, [](AsyncWebServerRequest *request) {
    const Puzzle *puzzle = request->hasParam("day")
        ? findPuzzle(request->getParam("day")->value()) : nullptr;
    if (!puzzle) {
      request->send(404, "text/plain", "Puzzle not found");
      return;
    }

    const char *input = puzzle->part1.inputData;
    request->send(request->beginResponse_P(200, "text/plain; charset=utf-8",
        reinterpret_cast<const uint8_t *>(input), strlen(input)));
  });
  server.on("/api/run", HTTP_GET, [](AsyncWebServerRequest *request) {
    const int64_t started = esp_timer_get_time();
    String output;
    if (request->hasParam("id")) {
      sendTaskResult(request, taskRunner.get(request->getParam("id")->value().toInt(),
                                            request->hasParam("consume")));
      return;
    }
    if (!request->hasParam("cmd")) {
      request->send(400, "application/json", "{\"error\":\"missing cmd\"}");
      return;
    }
    const String command = request->getParam("cmd")->value();
    if (command == "system-info") output = systemInfo();
    else {
      AsyncTaskFunction function = nullptr;
      const void *context = nullptr;
      String input;
      if (resolveTask(command, function, context, input)) {
        uint32_t jobId = 0;
        if (!taskRunner.start(function, context, input, jobId)) {
          request->send(503, "application/json", "{\"error\":\"too many jobs or task could not start\"}");
          return;
        }
        request->send(202, "application/json", "{\"jobId\":" + String(jobId) + ",\"pending\":true}");
        return;
      }
      request->send(404, "application/json", "{\"error\":\"unknown command\"}");
      return;
    }
    const uint32_t durationMs = (uint32_t)((esp_timer_get_time() - started) / 1000);
    String json = "{\"output\":" + jsonQuote(output) + ",\"durationMs\":" + String(durationMs) + "}";
    request->send(200, "application/json; charset=utf-8", json);
  });
  // Common captive portal probes from Apple, Android, Windows, and Firefox.
  server.on("/generate_204", HTTP_GET, redirectToPortal);
  server.on("/gen_204", HTTP_GET, redirectToPortal);
  server.on("/hotspot-detect.html", HTTP_GET, redirectToPortal);
  server.on("/library/test/success.html", HTTP_GET, redirectToPortal);
  server.on("/connecttest.txt", HTTP_GET, redirectToPortal);
  server.on("/ncsi.txt", HTTP_GET, redirectToPortal);
  server.onNotFound(redirectToPortal);
}
} // namespace

void setup() {
  Serial.begin(115200);
  delay(150);
  WiFi.mode(WIFI_AP);
  WiFi.setSleep(false);
  WiFi.softAPConfig(AP_IP, AP_IP, IPAddress(255, 255, 255, 0));
  WiFi.softAP(AP_SSID); // No password: open access point.
  dnsServer.start(DNS_PORT, "*", AP_IP);
  xTaskCreatePinnedToCore(dnsTask, "captive-dns", 3072, nullptr, 1, &dnsTaskHandle, 0);

  // Measure idle-loop capacity once after the WiFi and DNS services have started.
  esp_register_freertos_idle_hook_for_cpu(idleHook, 0);
  esp_register_freertos_idle_hook_for_cpu(idleHook, 1);
  delay(1200);
  idleBaseline[0] = idleTicks[0]; idleBaseline[1] = idleTicks[1];
  delay(900);
  const uint32_t calibrationDelta0 = idleTicks[0] - idleBaseline[0];
  const uint32_t calibrationDelta1 = idleTicks[1] - idleBaseline[1];
  idleCalibration[0] = max<uint32_t>(1, calibrationDelta0 * 1000 / 900);
  idleCalibration[1] = max<uint32_t>(1, calibrationDelta1 * 1000 / 900);
  idleBaseline[0] = idleTicks[0]; idleBaseline[1] = idleTicks[1];
  lastCpuSample = millis();

  setupRoutes();
  server.begin();
  Serial.printf("AdventOfCode AP ready at http://%s\n", WiFi.softAPIP().toString().c_str());
}

void loop() {
  updateCpuLoad();
  delay(100);
}
