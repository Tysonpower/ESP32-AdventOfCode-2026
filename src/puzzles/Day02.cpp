#include "Puzzle.h"

namespace {
class Day2Puzzle final : public Puzzle {
public:
  Day2Puzzle() {
    part1 = {"day-2-part-1", "Part 1", "The puzzle for Part 1 has not been implemented yet.", "No input data", sourceCodePart1(), runPart1};
    part2 = {"day-2-part-2", "Part 2", "The bonus puzzle for Part 2 has not been implemented yet.", "No input data", sourceCodePart2(), runPart2};
  }
  const char *id() const override { return "day-2"; }
  const char *title() const override { return "Day 2: Fulminating Farmland"; }
  const char *sourceCodePart2() const { return R"DAY2PART2(void executePart2(TaskOutput &output, const String &) const {
  output.println("Day 2, Part 2: Puzzle logic coming soon.");
})DAY2PART2"; }
  const char *sourceCodePart1() const { return R"DAY2CODE(void executePart1(TaskOutput &output, const String &) const {
  output.println("Day 2, Part 1: Puzzle logic coming soon.");
})DAY2CODE"; }

  void executePart1(TaskOutput &output, const String &) const { output.println("Day 2, Part 1: Puzzle logic coming soon."); }
  void executePart2(TaskOutput &output, const String &) const { output.println("Day 2, Part 2: Puzzle logic coming soon."); }

  static void runPart1(const void *context, TaskOutput &output, const String &input) {
    static_cast<const Day2Puzzle *>(context)->executePart1(output, input);
  }
  static void runPart2(const void *context, TaskOutput &output, const String &input) {
    static_cast<const Day2Puzzle *>(context)->executePart2(output, input);
  }
};
}

const Puzzle *createDay02Puzzle() {
  static const Day2Puzzle puzzle;
  return &puzzle;
}
