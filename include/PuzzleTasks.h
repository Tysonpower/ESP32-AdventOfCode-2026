#pragma once

#include <Arduino.h>

class TaskOutput;
void runDelayedTask(const void *context, TaskOutput &output, const String &input);
