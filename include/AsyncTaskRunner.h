#pragma once

#include <Arduino.h>
#include <freertos/semphr.h>

class AsyncTaskRunner;

class TaskOutput {
public:
  void print(const String &text);
  void println(const String &text = "");

private:
  friend class AsyncTaskRunner;
  TaskOutput(AsyncTaskRunner *runner, uint8_t slot, uint32_t jobId);
  AsyncTaskRunner *runner_;
  uint8_t slot_;
  uint32_t jobId_;
};

using AsyncTaskFunction = void (*)(const void *context, TaskOutput &output, const String &input);

struct AsyncTaskResult {
  bool found = false;
  bool pending = false;
  String output;
  uint32_t durationMs = 0;
};

// Runs arbitrary command functions outside the AsyncTCP task and retains results
// briefly so clients can poll without holding an HTTP request open.
class AsyncTaskRunner {
public:
  AsyncTaskRunner();
  bool start(AsyncTaskFunction function, const void *context, const String &input, uint32_t &jobId);
  AsyncTaskResult get(uint32_t jobId, bool consume = false);

private:
  struct Job {
    uint32_t id = 0;
    uint32_t completedAt = 0;
    int64_t startedUs = 0;
    uint32_t durationMs = 0;
    uint8_t state = 0; // 0 = free, 1 = running, 2 = complete
    AsyncTaskFunction function = nullptr;
    const void *context = nullptr;
    String input;
    String output;
  };
  struct TaskContext {
    AsyncTaskRunner *runner;
    uint32_t id;
    uint8_t slot;
  };

  static constexpr uint8_t JOB_COUNT = 8;
  static void taskEntry(void *arg);
  void execute(TaskContext *context);
  void append(uint8_t slot, uint32_t jobId, const String &text);
  friend class TaskOutput;

  Job jobs_[JOB_COUNT];
  SemaphoreHandle_t mutex_ = nullptr;
  uint32_t nextJobId_ = 1;
};
