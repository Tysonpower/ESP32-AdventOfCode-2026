#include "AsyncTaskRunner.h"
#include <esp_timer.h>
#include <new>
#include <utility>

AsyncTaskRunner::AsyncTaskRunner() : mutex_(xSemaphoreCreateMutex()) {}

TaskOutput::TaskOutput(AsyncTaskRunner *runner, uint8_t slot, uint32_t jobId)
    : runner_(runner), slot_(slot), jobId_(jobId) {}

void TaskOutput::print(const String &text) {
  if (runner_) runner_->append(slot_, jobId_, text);
}

void TaskOutput::println(const String &text) {
  print(text + "\n");
}

bool AsyncTaskRunner::start(AsyncTaskFunction function, const void *context, const String &input, uint32_t &jobId) {
  if (!function || !mutex_ || xSemaphoreTake(mutex_, portMAX_DELAY) != pdTRUE) return false;

  const uint32_t now = millis();
  int slot = -1;
  for (uint8_t i = 0; i < JOB_COUNT; ++i) {
    if (jobs_[i].state == 0 || (jobs_[i].state == 2 && now - jobs_[i].completedAt > 60000)) {
      slot = i;
      break;
    }
  }
  if (slot < 0) {
    xSemaphoreGive(mutex_);
    return false;
  }

  jobId = nextJobId_++;
  if (nextJobId_ == 0) nextJobId_ = 1;
  Job &job = jobs_[slot];
  job.id = jobId;
  job.completedAt = 0;
  job.startedUs = esp_timer_get_time();
  job.durationMs = 0;
  job.state = 1;
  job.function = function;
  job.context = context;
  job.input = input;
  job.output = "";
  xSemaphoreGive(mutex_);

  TaskContext *taskContext = new (std::nothrow) TaskContext{this, jobId, (uint8_t)slot};
  if (!taskContext) {
    if (xSemaphoreTake(mutex_, portMAX_DELAY) == pdTRUE) {
      job.state = 0;
      job.function = nullptr;
      xSemaphoreGive(mutex_);
    }
    return false;
  }

  if (xTaskCreatePinnedToCore(taskEntry, "aoc-command", 3072, taskContext, 1, nullptr, 1) != pdPASS) {
    delete taskContext;
    if (xSemaphoreTake(mutex_, portMAX_DELAY) == pdTRUE) {
      job.state = 0;
      job.function = nullptr;
      xSemaphoreGive(mutex_);
    }
    return false;
  }
  return true;
}

AsyncTaskResult AsyncTaskRunner::get(uint32_t jobId, bool consume) {
  AsyncTaskResult result;
  if (!mutex_ || xSemaphoreTake(mutex_, portMAX_DELAY) != pdTRUE) return result;
  for (Job &job : jobs_) {
    if (job.id != jobId || job.state == 0) continue;
    result.found = true;
    result.pending = job.state == 1;
    result.output = job.output;
    if (!result.pending) {
      result.durationMs = job.durationMs;
      if (consume) job = Job{};
    }
    break;
  }
  xSemaphoreGive(mutex_);
  return result;
}

void AsyncTaskRunner::taskEntry(void *arg) {
  TaskContext *context = static_cast<TaskContext *>(arg);
  context->runner->execute(context);
  delete context;
  vTaskDelete(nullptr);
}

void AsyncTaskRunner::execute(TaskContext *context) {
  if (!mutex_ || xSemaphoreTake(mutex_, portMAX_DELAY) != pdTRUE) return;
  Job &job = jobs_[context->slot];
  if (job.id != context->id || job.state != 1) {
    xSemaphoreGive(mutex_);
    return;
  }
  const int64_t startedUs = job.startedUs;
  const AsyncTaskFunction function = job.function;
  const void *functionContext = job.context;
  const String input = std::move(job.input);
  xSemaphoreGive(mutex_);

  TaskOutput output(this, context->slot, context->id);
  function(functionContext, output, input);
  const uint32_t durationMs = (uint32_t)((esp_timer_get_time() - startedUs) / 1000);

  if (xSemaphoreTake(mutex_, portMAX_DELAY) == pdTRUE) {
    if (job.id == context->id && job.state == 1) {
      job.durationMs = durationMs;
      job.completedAt = millis();
      job.function = nullptr;
      job.context = nullptr;
      job.state = 2;
    }
    xSemaphoreGive(mutex_);
  }
}

void AsyncTaskRunner::append(uint8_t slot, uint32_t jobId, const String &text) {
  if (!mutex_ || xSemaphoreTake(mutex_, portMAX_DELAY) != pdTRUE) return;
  Job &job = jobs_[slot];
  if (job.id == jobId && job.state == 1) job.output += text;
  xSemaphoreGive(mutex_);
}
