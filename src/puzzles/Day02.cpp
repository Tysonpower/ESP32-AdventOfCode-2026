#include "Puzzle.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

namespace {
class Day2Puzzle final : public Puzzle {
public:
  Day2Puzzle() {
    const char *input = inputData();
    part1 = {"day-2-part-1", "Part 1 · Robot Waypoints", descriptionPart1(), input, sourceCodePart1(), runPart1};
    part2 = {"day-2-part-2", "Part 2 · Greedy Robot Route", descriptionPart2(), input, sourceCodePart2(), runPart2};
  }

  const char *id() const override { return "day-2"; }
  const char *title() const override { return "Day 2: Fulminating Farmland"; }

  const char *inputData() const {
    return R"DAY2INPUT(vrroyvrorbryvryvrrbrvrvyvvvbrrorrrrrrybbvbbbrvrvbryoryvobbbyorbvbrborrvvyvyobroyvbyyovyyvybryvorrbvbryyyrryrvvbyyvvyyyrrrvrbboryyrrovryvoyroovvvvbovrrvbbrrvyvbvvyrobrvvvrybbryvrrvrvrrvrbbyrrvvvrorybyrryrrbrrbvvyybrybbryyvvvyrrboryyyrvorovybbbyvyrbyvbbrbbbbobryyrvrvvobvvvoryybvybrbrvbyryovvvbvvoobbrbyrryrbrrrvybvrrrorbryrbvbvbbbyvyvyrbbbbryboboobrrbovyvvborvrvyyvryrvrrrbvryybvbvyrboyyvrovyobyobroryboboyvyroybrybbbryybrrrvvyyooyorrrbvvrroyryrvbbbrbbbyybrbybybybborvbrbbybrrrbboyyybbrvryyvovoyroobyrbbobrovovrvyrybobryvvbrbvyrbbbrvryvovrrvrybbvbvvvrrbbrvbrvvrbybryyyoovryobybvybbbrybvvorrrrbyyyvbvorrbrrrryrvobyrrbbybbrvbvvyyoovybyyyryyovrrrrbvbyorbbbbvrryvyoboybbbvvorbbbbvoybbrroryorrvvryyyybyoyyybyoyorvvyorrrrbryvybyrbvvrrrbrrrrryvybvbbvrbybborroyborbvrboyryyrovbbbbvbrvoyvvrybrrrrbvrvvbvyyvbvbvyyrbvvrvrrbrybvrrybbbovvobrrrvvryvbrbrorryrrobrybbrrvrryrybyyorbvovbooryvrbybrroyvovobvbyvbryryvvrvrrrrborbbborbyrbryorbrorbrybrbbrvyryyvroyvbvyrvbroyrrvrvyyyrovoobbrrorvbyrrryryboyyoovrbobbobvr)DAY2INPUT";
  }

  const char *descriptionPart1() const {
    return R"DAY2DESC(You ride the train to its first stop: a large farm surrounded by fields. The Elves explain that you're not actually here for anything the farm grows; apparently, this farm also collects thunder from passing storms. This explains the surprisingly rumbly crates being loaded onto the train.

In an attempt to distance yourself from the noise, you take a walk and explore some of the farm. After a few minutes, you come across some Elves tinkering with an interesting-looking robot.

From a brief conversation, you learn that the robot's job is to follow a long series of colorful waypoints, automatically watering, fertilizing, and weeding as it travels. The Elves are trying to figure out how far the robot's current program will take it.

The waypoints repeat in this color pattern: red (r), orange (o), yellow (y), green (g), blue (b), violet (v). The robot starts at a red waypoint. Its program gives the color of each next waypoint, and the robot always travels to the next occurrence of that color.

For example, the program obbvb makes the robot travel distances 1, 3, 6, 1, and 5, for a total distance of 16. The programs roygbv, vbgyor, and vvvvvv produce distances 11, 30, and 35 respectively.

Analyze the provided robot program and calculate the total distance traveled.)DAY2DESC";
  }

  const char *descriptionPart2() const {
    return R"DAY2PART2DESC(Unfortunately, the robot's current program will not take it far enough. The Elves cannot type the letters needed to make the program longer, but they can rearrange the colors already in it.

Rearrange the instructions one at a time. At each waypoint, choose the remaining color that makes the robot travel the greatest possible distance to its next occurrence.

For example, the program rybryb can be rearranged to rrbbyy for a total distance of 32. The programs vrvbvg, groovyyoyo, and roygbvroygbvroygbv produce distances 33, 55, and 103 respectively.

Using the same input program as Part 1, greedily rearrange its instructions and calculate the resulting total distance.)DAY2PART2DESC";
  }

  const char *sourceCodePart1() const {
    return R"DAY2CODE(void executePart1(TaskOutput &output, const String &input) const {
  const char *colors = "roygbv";
  String program = input;
  program.trim();
  int currentPosition = 0; // The robot starts at red.
  uint64_t totalDistance = 0;
  uint32_t processed = 0;

  output.println(String("Starting at red; processing ") + String((unsigned long)program.length()) + " program characters...");
  for (size_t i = 0; i < program.length(); ++i) {
    const char instruction = program[i];
    if (isspace((unsigned char)instruction)) continue;

    const char *targetColor = strchr(colors, instruction);
    if (targetColor == nullptr) {
      output.println(String("Error: invalid waypoint color '") + instruction + "'. Use only r, o, y, g, b, and v.");
      return;
    }

    const int targetPosition = (int)(targetColor - colors);
    int distance = (targetPosition - currentPosition + 6) % 6;
    if (distance == 0) distance = 6; // The next waypoint of the same color is one full cycle away.
    totalDistance += (uint64_t)distance;
    currentPosition = targetPosition;
    ++processed;
    if (processed % 100 == 0) {
      output.println(String("Processed ") + String((unsigned long)processed) + " instructions; distance so far: " +
                     String((unsigned long long)totalDistance));
    }
  }

  char result[24];
  snprintf(result, sizeof(result), "%llu", (unsigned long long)totalDistance);
  output.println(String("Total distance traveled: ") + result);
})DAY2CODE";
  }

  const char *sourceCodePart2() const {
    return R"DAY2PART2(void executePart2(TaskOutput &output, const String &input) const {
  const char *colors = "roygbv";
  uint32_t remaining[6] = {0, 0, 0, 0, 0, 0};
  String program = input;
  program.trim();
  uint32_t instructionCount = 0;

  for (size_t i = 0; i < program.length(); ++i) {
    const char instruction = program[i];
    if (isspace((unsigned char)instruction)) continue;
    const char *color = strchr(colors, instruction);
    if (color == nullptr) {
      output.println(String("Error: invalid waypoint color '") + instruction + "'. Use only r, o, y, g, b, and v.");
      return;
    }
    ++remaining[color - colors];
    ++instructionCount;
  }

  int currentPosition = 0;
  uint64_t totalDistance = 0;
  String rearranged;
  rearranged.reserve(instructionCount);
  output.println(String("Greedily rearranging ") + String((unsigned long)instructionCount) + " instructions...");

  for (uint32_t step = 0; step < instructionCount; ++step) {
    int bestColor = -1;
    int bestDistance = -1;
    for (int color = 0; color < 6; ++color) {
      if (remaining[color] == 0) continue;
      int distance = (color - currentPosition + 6) % 6;
      if (distance == 0) distance = 6;
      if (distance > bestDistance) {
        bestDistance = distance;
        bestColor = color;
      }
    }

    --remaining[bestColor];
    totalDistance += (uint64_t)bestDistance;
    currentPosition = bestColor;
    rearranged += colors[bestColor];
    if ((step + 1) % 100 == 0) {
      output.println(String("Rearranged ") + String((unsigned long)(step + 1)) + " instructions; distance so far: " +
                     String((unsigned long long)totalDistance));
    }
  }

  output.println(String("Greedy rearrangement: ") + rearranged);
  char result[24];
  snprintf(result, sizeof(result), "%llu", (unsigned long long)totalDistance);
  output.println(String("Total distance after rearranging: ") + result);
})DAY2PART2";
  }

  void executePart1(TaskOutput &output, const String &input) const {
    const char *colors = "roygbv";
    String program = input;
    program.trim();
    int currentPosition = 0;
    uint64_t totalDistance = 0;
    uint32_t processed = 0;

    output.println(String("Starting at red; processing ") + String((unsigned long)program.length()) + " program characters...");
    for (size_t i = 0; i < program.length(); ++i) {
      const char instruction = program[i];
      if (isspace((unsigned char)instruction)) continue;

      const char *targetColor = strchr(colors, instruction);
      if (targetColor == nullptr) {
        output.println(String("Error: invalid waypoint color '") + instruction + "'. Use only r, o, y, g, b, and v.");
        return;
      }

      const int targetPosition = (int)(targetColor - colors);
      int distance = (targetPosition - currentPosition + 6) % 6;
      if (distance == 0) distance = 6;
      totalDistance += (uint64_t)distance;
      currentPosition = targetPosition;
      ++processed;
      if (processed % 100 == 0) {
        output.println(String("Processed ") + String((unsigned long)processed) + " instructions; distance so far: " +
                       String((unsigned long long)totalDistance));
      }
    }

    char result[24];
    snprintf(result, sizeof(result), "%llu", (unsigned long long)totalDistance);
    output.println(String("Total distance traveled: ") + result);
  }

  void executePart2(TaskOutput &output, const String &input) const {
    const char *colors = "roygbv";
    uint32_t remaining[6] = {0, 0, 0, 0, 0, 0};
    String program = input;
    program.trim();
    uint32_t instructionCount = 0;

    for (size_t i = 0; i < program.length(); ++i) {
      const char instruction = program[i];
      if (isspace((unsigned char)instruction)) continue;
      const char *color = strchr(colors, instruction);
      if (color == nullptr) {
        output.println(String("Error: invalid waypoint color '") + instruction + "'. Use only r, o, y, g, b, and v.");
        return;
      }
      ++remaining[color - colors];
      ++instructionCount;
    }

    int currentPosition = 0;
    uint64_t totalDistance = 0;
    String rearranged;
    rearranged.reserve(instructionCount);
    output.println(String("Greedily rearranging ") + String((unsigned long)instructionCount) + " instructions...");

    for (uint32_t step = 0; step < instructionCount; ++step) {
      int bestColor = -1;
      int bestDistance = -1;
      for (int color = 0; color < 6; ++color) {
        if (remaining[color] == 0) continue;
        int distance = (color - currentPosition + 6) % 6;
        if (distance == 0) distance = 6;
        if (distance > bestDistance) {
          bestDistance = distance;
          bestColor = color;
        }
      }

      --remaining[bestColor];
      totalDistance += (uint64_t)bestDistance;
      currentPosition = bestColor;
      rearranged += colors[bestColor];
      if ((step + 1) % 100 == 0) {
        output.println(String("Rearranged ") + String((unsigned long)(step + 1)) + " instructions; distance so far: " +
                       String((unsigned long long)totalDistance));
      }
    }

    output.println(String("Greedy rearrangement: ") + rearranged);
    char result[24];
    snprintf(result, sizeof(result), "%llu", (unsigned long long)totalDistance);
    output.println(String("Total distance after rearranging: ") + result);
  }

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
