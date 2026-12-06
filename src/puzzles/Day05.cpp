#include "Puzzle.h"
#include <bitset>
#include <memory>
#include <new>
#include <ctype.h>
#include <stdio.h>
#include <string>
#include <unordered_set>
#include <vector>

namespace {
class Day5Puzzle final : public Puzzle {
public:
  Day5Puzzle() {
    const char *input = inputData();
    part1 = {"day-5-part-1", "Part 1 · Microwave Buttons", descriptionPart1(), input, sourceCodePart1(), runPart1};
    part2 = {"day-5-part-2", "Part 2 · Four-Digit Display", descriptionPart2(), input, sourceCodePart2(), runPart2};
  }

  const char *id() const override { return "day-5"; }
  const char *title() const override { return "Day 5: Rhythmic Factory"; }

private:
  static const char *inputData() {
    return R"DAY5INPUT([*9] [bksp] [oct] [/2] [9] [0->1] [*7] [5] [1->9])DAY5INPUT";
  }

  static const char *descriptionPart1() {
    return R"DAY5DESC(The Elves need to know what cook times their microwave can display. Start at 0 and use any available button up to three times in total.

[A] appends digits, [*A] multiplies, [/A] divides and rounds down, and [A->B] replaces every occurrence of A with B. [oct] rewrites the value using its octal digits, and [bksp] removes the last digit.

Add every distinct reachable value once, including 0. The sample buttons reach 22 distinct values with a sum of 4268.)DAY5DESC";
  }

  static const char *sourceCodePart1() {
    return R"DAY5CODE(enum class Operation { Append, Multiply, Divide, Replace, Octal, Backspace };

struct Button {
  Operation operation;
  uint64_t number = 0;
  std::string from;
  std::string to;
};

static bool parseNumber(const std::string &digits, uint64_t &value) {
  if (digits.empty()) return false;
  value = 0;
  for (char digit : digits) {
    if (digit < '0' || digit > '9') return false;
    const unsigned n = digit - '0';
    if (value > (UINT64_MAX - n) / 10) return false;
    value = value * 10 + n;
  }
  return true;
}

static bool parseButton(const std::string &label, Button &button) {
  if (label.empty()) return false;
  if (label == "oct") {
    button.operation = Operation::Octal;
    return true;
  }
  if (label == "bksp") {
    button.operation = Operation::Backspace;
    return true;
  }
  const auto arrow = label.find("->");
  if (arrow != std::string::npos) {
    button.operation = Operation::Replace;
    button.from = label.substr(0, arrow);
    button.to = label.substr(arrow + 2);
    return parseNumber(button.from, button.number) && parseNumber(button.to, button.number);
  }
  if (label[0] == '*' || label[0] == '/') {
    const bool divide = label[0] == '/';
    button.operation = divide ? Operation::Divide : Operation::Multiply;
    return parseNumber(label.substr(1), button.number) && (!divide || button.number != 0);
  }
  button.operation = Operation::Append;
  button.to = label;
  return parseNumber(label, button.number);
}

static bool press(const Button &button, uint64_t value, uint64_t &result) {
  char digits[24];
  switch (button.operation) {
    case Operation::Multiply:
      if (button.number != 0 && value > UINT64_MAX / button.number) return false;
      result = value * button.number;
      return true;
    case Operation::Divide:
      result = value / button.number;
      return true;
    case Operation::Backspace:
      result = value / 10;
      return true;
    case Operation::Octal:
      snprintf(digits, sizeof(digits), "%llo", (unsigned long long)value);
      return parseNumber(digits, result);
    case Operation::Append:
      snprintf(digits, sizeof(digits), "%llu", (unsigned long long)value);
      return parseNumber(std::string(digits) + button.to, result);
    case Operation::Replace: {
      snprintf(digits, sizeof(digits), "%llu", (unsigned long long)value);
      std::string display(digits);
      size_t pos = 0;
      while ((pos = display.find(button.from, pos)) != std::string::npos) {
        display.replace(pos, button.from.size(), button.to);
        pos += button.to.size();
      }
      return parseNumber(display, result);
    }
  }
  return false;
}

static void runPart1(const void *, TaskOutput &output, const String &input) {
  std::vector<Button> buttons;
  const std::string document(input.c_str());
  size_t pos = 0;
  while (pos < document.size()) {
    if (isspace(static_cast<unsigned char>(document[pos]))) {
      ++pos;
      continue;
    }
    const size_t end = document.find(']', pos);
    Button button;
    if (document[pos] != '[' || end == std::string::npos ||
        !parseButton(document.substr(pos + 1, end - pos - 1), button)) {
      output.println("Error: invalid microwave button.");
      return;
    }
    buttons.push_back(button);
    pos = end + 1;
  }

  std::unordered_set<uint64_t> seen{0};
  std::vector<uint64_t> frontier{0};
  uint64_t sum = 0;
  unsigned attempts = 0;
  for (unsigned depth = 1; depth <= 3 && !frontier.empty(); ++depth) {
    std::vector<uint64_t> next;
    for (uint64_t value : frontier) {
      for (const Button &button : buttons) {
        if (++attempts % 1024 == 0) vTaskDelay(1);
        uint64_t result;
        if (!press(button, value, result)) {
          output.println("Error: display value exceeds the 64-bit range.");
          return;
        }
        // A value reached earlier can already use the same buttons with more presses left.
        if (!seen.insert(result).second) continue;
        if (sum > UINT64_MAX - result) {
          output.println("Error: sum exceeds the 64-bit range.");
          return;
        }
        sum += result;
        if (depth < 3) next.push_back(result);
      }
    }
    frontier.swap(next);
  }

  output.println(String("Distinct reachable values: ") + String((unsigned long)seen.size()));
  char result[24];
  snprintf(result, sizeof(result), "%llu", (unsigned long long)sum);
  output.println(String("Sum of reachable values: ") + result);
})DAY5CODE";
  }

  enum class Operation { Append, Multiply, Divide, Replace, Octal, Backspace };

  struct Button {
    Operation operation;
    uint64_t number = 0;
    std::string from;
    std::string to;
  };

  static bool parseNumber(const std::string &digits, uint64_t &value) {
    if (digits.empty()) return false;
    value = 0;
    for (char digit : digits) {
      if (digit < '0' || digit > '9') return false;
      const unsigned n = digit - '0';
      if (value > (UINT64_MAX - n) / 10) return false;
      value = value * 10 + n;
    }
    return true;
  }

  static bool parseButton(const std::string &label, Button &button) {
    if (label.empty()) return false;
    if (label == "oct") {
      button.operation = Operation::Octal;
      return true;
    }
    if (label == "bksp") {
      button.operation = Operation::Backspace;
      return true;
    }
    const auto arrow = label.find("->");
    if (arrow != std::string::npos) {
      button.operation = Operation::Replace;
      button.from = label.substr(0, arrow);
      button.to = label.substr(arrow + 2);
      return parseNumber(button.from, button.number) && parseNumber(button.to, button.number);
    }
    if (label[0] == '*' || label[0] == '/') {
      const bool divide = label[0] == '/';
      button.operation = divide ? Operation::Divide : Operation::Multiply;
      return parseNumber(label.substr(1), button.number) && (!divide || button.number != 0);
    }
    button.operation = Operation::Append;
    button.to = label;
    return parseNumber(label, button.number);
  }

  static bool press(const Button &button, uint64_t value, uint64_t &result) {
    char digits[24];
    switch (button.operation) {
      case Operation::Multiply:
        if (button.number != 0 && value > UINT64_MAX / button.number) return false;
        result = value * button.number;
        return true;
      case Operation::Divide:
        result = value / button.number;
        return true;
      case Operation::Backspace:
        result = value / 10;
        return true;
      case Operation::Octal:
        snprintf(digits, sizeof(digits), "%llo", (unsigned long long)value);
        return parseNumber(digits, result);
      case Operation::Append:
        snprintf(digits, sizeof(digits), "%llu", (unsigned long long)value);
        return parseNumber(std::string(digits) + button.to, result);
      case Operation::Replace: {
        snprintf(digits, sizeof(digits), "%llu", (unsigned long long)value);
        std::string display(digits);
        size_t pos = 0;
        while ((pos = display.find(button.from, pos)) != std::string::npos) {
          display.replace(pos, button.from.size(), button.to);
          pos += button.to.size();
        }
        return parseNumber(display, result);
      }
    }
    return false;
  }

  static bool parseButtons(const String &input, std::vector<Button> &buttons, TaskOutput &output) {
    const std::string document(input.c_str());
    size_t pos = 0;
    while (pos < document.size()) {
      if (isspace(static_cast<unsigned char>(document[pos]))) {
        ++pos;
        continue;
      }
      const size_t end = document.find(']', pos);
      Button button;
      if (document[pos] != '[' || end == std::string::npos ||
          !parseButton(document.substr(pos + 1, end - pos - 1), button)) {
        output.println("Error: invalid microwave button.");
        return false;
      }
      buttons.push_back(button);
      pos = end + 1;
    }
    return true;
  }

  static void runPart1(const void *, TaskOutput &output, const String &input) {
    std::vector<Button> buttons;
    if (!parseButtons(input, buttons, output)) return;
    std::unordered_set<uint64_t> seen{0};
    std::vector<uint64_t> frontier{0};
    uint64_t sum = 0;
    unsigned attempts = 0;
    for (unsigned depth = 1; depth <= 3 && !frontier.empty(); ++depth) {
      std::vector<uint64_t> next;
      for (uint64_t value : frontier) {
        for (const Button &button : buttons) {
          if (++attempts % 1024 == 0) vTaskDelay(1);
          uint64_t result;
          if (!press(button, value, result)) {
            output.println("Error: display value exceeds the 64-bit range.");
            return;
          }
          // A value reached earlier can already use the same buttons with more presses left.
          if (!seen.insert(result).second) continue;
          if (sum > UINT64_MAX - result) {
            output.println("Error: sum exceeds the 64-bit range.");
            return;
          }
          sum += result;
          if (depth < 3) next.push_back(result);
        }
      }
      frontier.swap(next);
    }

    output.println(String("Distinct reachable values: ") + String((unsigned long)seen.size()));
    char result[24];
    snprintf(result, sizeof(result), "%llu", (unsigned long long)sum);
    output.println(String("Sum of reachable values: ") + result);
  }

  static const char *descriptionPart2() {
    return "Starting from 0, use the same buttons as often as you like. If a button would produce a value above 9999, the display stays unchanged. Sum all distinct reachable values. The sample sum is 35332647.";
  }

  static const char *sourceCodePart2() {
    return R"DAY5CODE(// Reuses the button parser and operations from Part 1.
static void runPart2(const void *, TaskOutput &output, const String &input) {
  std::vector<Button> buttons;
  if (!parseButtons(input, buttons, output)) return;

  constexpr size_t displayValues = 10000;
  std::unique_ptr<std::bitset<displayValues>> seen(new (std::nothrow) std::bitset<displayValues>());
  std::unique_ptr<uint16_t[]> queue(new (std::nothrow) uint16_t[displayValues]);
  if (!seen || !queue) {
    output.println("Error: not enough memory to explore the display values.");
    return;
  }

  seen->set(0);
  queue[0] = 0;
  size_t count = 1;
  uint32_t sum = 0;
  unsigned attempts = 0;
  for (size_t head = 0; head < count; ++head) {
    for (const Button &button : buttons) {
      if (++attempts % 1024 == 0) vTaskDelay(1);
      uint64_t result;
      // A rejected press leaves the already visited value unchanged.
      if (!press(button, queue[head], result) || result >= displayValues) continue;
      if (seen->test(result)) continue;
      seen->set(result);
      queue[count++] = static_cast<uint16_t>(result);
      sum += static_cast<uint32_t>(result);
    }
  }

  output.println(String("Distinct reachable values: ") + String((unsigned long)count));
  output.println(String("Sum of reachable values: ") + String((unsigned long)sum));
})DAY5CODE";
  }

  static void runPart2(const void *, TaskOutput &output, const String &input) {
    std::vector<Button> buttons;
    if (!parseButtons(input, buttons, output)) return;

    constexpr size_t displayValues = 10000;
    std::unique_ptr<std::bitset<displayValues>> seen(new (std::nothrow) std::bitset<displayValues>());
    std::unique_ptr<uint16_t[]> queue(new (std::nothrow) uint16_t[displayValues]);
    if (!seen || !queue) {
      output.println("Error: not enough memory to explore the display values.");
      return;
    }

    seen->set(0);
    queue[0] = 0;
    size_t count = 1;
    uint32_t sum = 0;
    unsigned attempts = 0;
    for (size_t head = 0; head < count; ++head) {
      for (const Button &button : buttons) {
        if (++attempts % 1024 == 0) vTaskDelay(1);
        uint64_t result;
        // A rejected press leaves the already visited value unchanged.
        if (!press(button, queue[head], result) || result >= displayValues) continue;
        if (seen->test(result)) continue;
        seen->set(result);
        queue[count++] = static_cast<uint16_t>(result);
        sum += static_cast<uint32_t>(result);
      }
    }

    output.println(String("Distinct reachable values: ") + String((unsigned long)count));
    output.println(String("Sum of reachable values: ") + String((unsigned long)sum));
  }
};
}

const Puzzle *createDay05Puzzle() {
  static const Day5Puzzle puzzle;
  return &puzzle;
}
