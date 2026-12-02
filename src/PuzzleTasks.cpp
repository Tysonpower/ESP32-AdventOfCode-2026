#include "PuzzleTasks.h"
#include "AsyncTaskRunner.h"

void runDelayedTask(const void *, TaskOutput &output, const String &) {
  output.println("Waiting 5 seconds …");
  vTaskDelay(pdMS_TO_TICKS(5000));
  output.println("Hello World!");
}
