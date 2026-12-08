#include "Puzzle.h"
#include <errno.h>
#include <stdlib.h>

namespace {
class Day8Puzzle final : public Puzzle {
public:
  Day8Puzzle() {
    const char *input = inputData();
    part1 = {"day-8-part-1", "Part 1 · Extract the Password", descriptionPart1(), input, sourceCodePart1(), runPart1};
    part2 = {"day-8-part-2", "Part 2 · Shifted Password", descriptionPart2(), input, sourceCodePart2(), runPart2};
  }

  const char *id() const override { return "day-8"; }
  const char *title() const override { return "Day 8: Word Pass"; }

private:
  static const char *inputData() {
    return R"DAY8INPUT(Seed: bvdhtkmq
Password start: 1351
Password length: 16)DAY8INPUT";
  }

  static const char *descriptionPart1() {
    return R"DAY8DESC(Start with the seed. At step N, take N letters starting at the Nth letter and append them in reverse order.

Read the password from the specified start position, counting from 1. The example uses seed abcde, start 60, and length 8. Its password is dceacbed.)DAY8DESC";
  }

  static const char *sourceCodePart1() {
    return R"DAY8CODE(static void extractPassword(TaskOutput &output, const String &input, uint64_t shift) {
  String seed;
  uint64_t start = 0;
  uint64_t length = 0;
  auto readNumber = [](const String &value, uint64_t &number) {
    if (value.isEmpty()) return false;
    for (size_t i = 0; i < value.length(); ++i) {
      if (value[i] < '0' || value[i] > '9') return false;
    }
    errno = 0;
    number = strtoull(value.c_str(), nullptr, 10);
    return errno != ERANGE && number != 0;
  };

  size_t cursor = 0;
  while (cursor < input.length()) {
    size_t end = input.indexOf('\n', cursor);
    if (end == (size_t)-1) end = input.length();
    String line = input.substring(cursor, end);
    cursor = end + 1;
    line.trim();
    if (line.isEmpty()) continue;
    const int colon = line.indexOf(':');
    if (colon >= 0) {
      String label = line.substring(0, colon);
      String value = line.substring(colon + 1);
      label.trim();
      value.trim();
      if (label == "Seed" && seed.isEmpty() && !value.isEmpty()) {
        seed = value;
        continue;
      }
      if (label == "Password start" && !start && readNumber(value, start)) continue;
      if (label == "Password length" && !length && readNumber(value, length)) continue;
    }
    output.println("Error: invalid or duplicate password parameter.");
    return;
  }

  if (start && start <= UINT64_MAX - shift) start += shift;
  else start = 0;

  if (seed.isEmpty() || !start || !length || length >= SIZE_MAX ||
      length - 1 > UINT64_MAX - start) {
    output.println("Error: missing parameters or password range is too large.");
    return;
  }
  for (size_t i = 0; i < seed.length(); ++i) {
    const char letter = seed[i];
    if ((letter < 'a' || letter > 'z') && (letter < 'A' || letter > 'Z')) {
      output.println("Error: the seed must contain only letters.");
      return;
    }
  }

  if (seed.length() == 1 && start + (length - 1) > 2) {
    output.println("Error: the seed is too short for the extension rule.");
    return;
  }

  String password;
  if (!password.reserve(static_cast<size_t>(length))) {
    output.println("Error: not enough memory for the password.");
    return;
  }
  output.println("Tracing password positions back to the seed...");
  unsigned work = 0;
  for (uint64_t i = 0; i < length; ++i) {
    uint64_t position = start - 1 + i;
    while (position >= seed.length()) {
      if (++work % 256 == 0) vTaskDelay(1);
      const uint64_t offset = position - seed.length();
      uint64_t low = 1;
      uint64_t high = 6074001000ULL; // Its triangular number exceeds UINT64_MAX.
      while (low < high) {
        const uint64_t step = low + (high - low) / 2;
        const uint64_t a = step % 2 ? step : step / 2;
        const uint64_t b = step % 2 ? (step + 1) / 2 : step + 1;
        if (a > offset / b) high = step;
        else low = step + 1;
      }

      const uint64_t step = low;
      const uint64_t previous = step % 2 ? step * ((step - 1) / 2) : (step / 2) * (step - 1);
      if (2 * step - 2 >= seed.length() + previous) {
        output.println("Error: the seed is too short for the extension rule.");
        return;
      }
      // This block copies source positions [step-1, 2*step-2] in reverse.
      position = 2 * step - 2 - (offset - previous);
    }
    if (!password.concat(seed[static_cast<size_t>(position)])) {
      output.println("Error: not enough memory for the password.");
      return;
    }
  }
  output.println(String("Password: ") + password);
})DAY8CODE";
  }

  static void extractPassword(TaskOutput &output, const String &input, uint64_t shift) {
    String seed;
    uint64_t start = 0;
    uint64_t length = 0;
    auto readNumber = [](const String &value, uint64_t &number) {
      if (value.isEmpty()) return false;
      for (size_t i = 0; i < value.length(); ++i) {
        if (value[i] < '0' || value[i] > '9') return false;
      }
      errno = 0;
      number = strtoull(value.c_str(), nullptr, 10);
      return errno != ERANGE && number != 0;
    };

    size_t cursor = 0;
    while (cursor < input.length()) {
      size_t end = input.indexOf('\n', cursor);
      if (end == (size_t)-1) end = input.length();
      String line = input.substring(cursor, end);
      cursor = end + 1;
      line.trim();
      if (line.isEmpty()) continue;
      const int colon = line.indexOf(':');
      if (colon >= 0) {
        String label = line.substring(0, colon);
        String value = line.substring(colon + 1);
        label.trim();
        value.trim();
        if (label == "Seed" && seed.isEmpty() && !value.isEmpty()) {
          seed = value;
          continue;
        }
        if (label == "Password start" && !start && readNumber(value, start)) continue;
        if (label == "Password length" && !length && readNumber(value, length)) continue;
      }
      output.println("Error: invalid or duplicate password parameter.");
      return;
    }

    if (start && start <= UINT64_MAX - shift) start += shift;
    else start = 0;

    if (seed.isEmpty() || !start || !length || length >= SIZE_MAX ||
        length - 1 > UINT64_MAX - start) {
      output.println("Error: missing parameters or password range is too large.");
      return;
    }
    for (size_t i = 0; i < seed.length(); ++i) {
      const char letter = seed[i];
      if ((letter < 'a' || letter > 'z') && (letter < 'A' || letter > 'Z')) {
        output.println("Error: the seed must contain only letters.");
        return;
      }
    }

    if (seed.length() == 1 && start + (length - 1) > 2) {
      output.println("Error: the seed is too short for the extension rule.");
      return;
    }

    String password;
    if (!password.reserve(static_cast<size_t>(length))) {
      output.println("Error: not enough memory for the password.");
      return;
    }
    output.println("Tracing password positions back to the seed...");
    unsigned work = 0;
    for (uint64_t i = 0; i < length; ++i) {
      uint64_t position = start - 1 + i;
      while (position >= seed.length()) {
        if (++work % 256 == 0) vTaskDelay(1);
        const uint64_t offset = position - seed.length();
        uint64_t low = 1;
        uint64_t high = 6074001000ULL; // Its triangular number exceeds UINT64_MAX.
        while (low < high) {
          const uint64_t step = low + (high - low) / 2;
          const uint64_t a = step % 2 ? step : step / 2;
          const uint64_t b = step % 2 ? (step + 1) / 2 : step + 1;
          if (a > offset / b) high = step;
          else low = step + 1;
        }

        const uint64_t step = low;
        const uint64_t previous = step % 2 ? step * ((step - 1) / 2) : (step / 2) * (step - 1);
        if (2 * step - 2 >= seed.length() + previous) {
          output.println("Error: the seed is too short for the extension rule.");
          return;
        }
        // This block copies source positions [step-1, 2*step-2] in reverse.
        position = 2 * step - 2 - (offset - previous);
      }
      if (!password.concat(seed[static_cast<size_t>(position)])) {
        output.println("Error: not enough memory for the password.");
        return;
      }
    }
    output.println(String("Password: ") + password);
  }

  static void runPart1(const void *, TaskOutput &output, const String &input) {
    extractPassword(output, input, 0);
  }

  static void runPart2(const void *, TaskOutput &output, const String &input) {
    extractPassword(output, input, 100000000000000ULL);
  }

  static const char *descriptionPart2() {
    return "Add 100000000000000 to Password start and extract the password "
           "using the same seed and length. The example password is edebcaac.";
  }

  static const char *sourceCodePart2() {
    return R"DAY8CODE(// Uses the password extractor shown in Part 1.
static void runPart2(const void *, TaskOutput &output, const String &input) {
  extractPassword(output, input, 100000000000000ULL);
})DAY8CODE";
  }
};
}

const Puzzle *createDay08Puzzle() {
  static const Day8Puzzle puzzle;
  return &puzzle;
}
