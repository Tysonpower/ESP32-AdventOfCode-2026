#pragma once

#include <Arduino.h>
#include "AsyncTaskRunner.h"

struct PuzzlePart {
  PuzzlePart() = default;
  PuzzlePart(const char *partId, const char *partTitle, const char *partDescription,
             const char *partInput, const char *partCode, AsyncTaskFunction partTask)
      : id(partId), title(partTitle), description(partDescription), inputData(partInput),
        sourceCode(partCode), task(partTask) {}
  const char *id = "";
  const char *title = "";
  const char *description = "";
  const char *inputData = "";
  const char *sourceCode = "";
  AsyncTaskFunction task = nullptr;
};

class Puzzle {
public:
  virtual ~Puzzle() = default;
  virtual const char *id() const = 0;
  virtual const char *title() const = 0;

  PuzzlePart part1;
  PuzzlePart part2;
};

const Puzzle *const *getPuzzles(size_t &count);
const Puzzle *findPuzzle(const String &id);
