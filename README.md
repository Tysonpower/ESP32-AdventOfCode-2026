# ESP32 Advent of Code 2026

<img width="1279" height="716" alt="image" src="https://github.com/user-attachments/assets/a63fd1ea-1f0c-4846-8822-686aa0d37f2b" />
<br><br>

PlatformIO firmware for an ESP32-S3 using the Arduino framework on top of FreeRTOS.
It starts an open Wi-Fi access point named **AdventOfCode**, serves a captive portal
and dashboard, and exposes system information and the Advent of Code puzzles.

## Build and flash

1. Install PlatformIO Core or the PlatformIO IDE extension.
2. Connect an ESP32-S3 DevKitC-1 over USB.
3. Run `pio run -t upload` from this directory. Use `pio device monitor` to view
   the serial log (115200 baud).
4. Join the **AdventOfCode** Wi-Fi network. It has no password. The dashboard
   should open automatically; otherwise visit `http://192.168.4.1/`.

The dashboard reports free heap and per-core CPU utilization. Puzzle tasks run on
the ESP32 and return their measured execution time in the terminal.

## Puzzle structure

Each day lives in its own file under `src/puzzles` (for example, `Day01.cpp`). The
day class keeps its title and shared input together with separate descriptions, source
views, and task functions for both puzzle parts. Register each new day in
`src/PuzzleRegistry.cpp`; shared task infrastructure stays outside the day files.

## Notes

- The selected PlatformIO target is the generic `esp32-s3-devkitc-1` board. Change
  `board` in `platformio.ini` if your module uses another ESP32-S3 board definition.
- The per-core load is estimated from FreeRTOS idle-hook activity, with an idle-loop
  baseline sampled during startup. Treat it as a live estimate rather than a calibrated
  power measurement.
- The AP is intentionally open and the HTTP interface has no authentication. Use it
  only in a controlled environment.
