#include "Puzzle.h"

// Add one factory for every puzzle file in src/puzzles.
const Puzzle *createDay01Puzzle();
const Puzzle *createDay02Puzzle();
const Puzzle *createDay03Puzzle();
const Puzzle *createDay04Puzzle();
const Puzzle *createDay05Puzzle();
const Puzzle *createDay06Puzzle();
const Puzzle *createDay07Puzzle();
const Puzzle *createDay08Puzzle();
const Puzzle *createDay09Puzzle();
const Puzzle *createDay10Puzzle();

namespace {
const Puzzle *const PUZZLES[] = {
  createDay01Puzzle(),
  createDay02Puzzle(),
  createDay03Puzzle(),
  createDay04Puzzle(),
  createDay05Puzzle(),
  createDay06Puzzle(),
  createDay07Puzzle(),
  createDay08Puzzle(),
  createDay09Puzzle(),
  createDay10Puzzle(),
};
}

const Puzzle *const *getPuzzles(size_t &count) {
  count = sizeof(PUZZLES) / sizeof(PUZZLES[0]);
  return PUZZLES;
}

const Puzzle *findPuzzle(const String &id) {
  size_t count = 0;
  const Puzzle *const *puzzles = getPuzzles(count);
  for (size_t i = 0; i < count; ++i) {
    if (id == puzzles[i]->id()) return puzzles[i];
  }
  return nullptr;
}
