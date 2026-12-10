#include "Puzzle.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <deque>
#include <memory>
#include <new>
#include <stdio.h>
#include <vector>

namespace {
class Day10Puzzle final : public Puzzle {
public:
  Day10Puzzle() {
    const char *input = inputData();
    part1 = {"day-10-part-1", "Part 1 · Reach the Shelters", descriptionPart1(), input, runPart1};
    part2 = {"day-10-part-2", "Part 2 · Broadcast Mode",
             "Each instruction moves all robots in the same direction when possible. Find the shortest broadcast that puts every robot in a shelter, then multiply the region counts.", input, runPart2};
  }

  const char *id() const override { return "day-10"; }
  const char *title() const override { return "Day 10: Icy Expanse"; }

private:
  static const char *inputData() {
    return R"DAY10INPUT(#################################
#@#.....#@#.....#@..#...#@......#
#.#.###.#.#.#####.###.#.#.#######
#.#.#...#.#.#...#.....#.#.#.....#
#.#.#.###.#.#.###.#####.#.#.###.#
#...#.#.#.#.#...#.....#.#...#.#.#
#.###.#.#.#.###.#####.###.###.###
#...#..S#......S#......S#......S#
#################################

#########################################################################
#@....#@....#@....#@....#@#...#@....#@....#@..#.#@....#@....#@....#@#.#.#
#.###.#.#####.###.###.#.#.###.#.#########.#.#.#.#####.#####.#.#####.#.#.#
#.#.#.#.#...#.#.#.#...#.#...#.#.....#...#.#.#.#.#.....#.....#.#...#.#.#.#
###.#.#.#.###.#.#.#####.#.###.#####.#.#.#.#.###.#.###.#.###.#.#.#.#.#.#.#
#....S#....S#...#S#....S#....S#....S#.#..S#....S#...#S#.#..S#...#S#....S#
#########################################################################

#########################################
#@......#@..#.#.#@..#...#@..#...#@....#.#
#.#.###.###.#.#.#.#.###.#.#.#.###.###.#.#
#.#.#.#.#...#.#.#.#...#.#.#.#...#...#...#
#.#.#.#.#.###.#.#.#####.#.#.###.###.#####
#.#.#.#.#.....#.#.#...#.#.#...#.#...#...#
#.#.#.#.#.#####.#.#.#.#.#.#####.#.#####.#
#.#.#..S#......S#...#..S#......S#......S#
#########################################

#################################################
#@..#.........#.#@..........#...#@....#.........#
#.#.#######.#.#.#.#######.#.###.#.#####.#######.#
#.#.........#...#.#.#...#.#...#.#.#.....#.....#.#
#.#######.#######.#.#.#.#.###.#.#.#.#####.###.#.#
#.......#.#.....#.#.#.#.#...#.#.#...#...#...#...#
#######.###.###.#.#.#.#####.#.#.#.#####.#########
#.....#.....#.#.#.#.#.#.....#...#.#...#.......#.#
#.###.#####.#.#.#.#.#.###.#####.#.#.#.#####.#.#.#
#...#.....#...#.#...#...#.#...#.#.#.#.....#.#...#
###.#########.#.###.###.#.#.###.#.#.#####.#.#####
#.#...#.......#.#.#.#...#.#.....#...#.....#.....#
#.###.#########.#.#.#.###.#.#########.#########.#
#...#...#.....#.#...#...#.#.#...#...#...#.....#.#
#.#####.#.###.#.#.#####.#.#.###.#.#.###.###.#.#.#
#.........#....S#.....#...#....S#.#.........#..S#
#################################################

#################################################################################################
#@....#...#...#.......#...........#.............#@..#.............#.........#.............#.....#
#.###.#.#.###.#.###.#.#.#.#######.#.###.#######.#.###.#######.#.#.#.#.#######.#.#####.#####.###.#
#...#...#...#.#.#.#.#...#.#...#.#.#...#.#...#...#.#...#.....#.#.#...#.#.......#...#...#.....#...#
#.#.#######.#.#.#.#.#######.#.#.#.###.###.#.#####.#.###.###.#.#.#######.#########.#####.#####.###
#.#...#.#...#.....#.........#.#.......#...#.....#.#...#...#.#.#...............#...#...#.....#...#
#.###.#.#.###################.#########.#######.#.#.#####.#.###########.#######.###.#.#####.###.#
#...#.#.#.#.................#.#...#.....#...#...#...#.....#...#.......#.#.......#...#.........#.#
#####.#.#.#.###############.#.#.#.#.#####.###.#.#.###.#######.#.#####.#.#.#######.#######.#####.#
#.....#.....#.....#.......#.#...#...#.....#...#.#.#.#.#.....#...#...#.#.#...#.....#.....#.#.....#
#.###########.###.#.#.###.#.#######.#.#.###.###.#.#.#.###.#.#######.#.###.#.#.#####.###.###.###.#
#.........#.#.#.#...#...#.#...#...#.#.#...#...#.#.#.#...#.#.......#.#...#.#.#...#...#.....#.#.#.#
#.#######.#.#.#.#######.#.###.#.#.#.#####.###.###.#.###.#.#######.#.###.#.#.#.###.#######.#.#.#.#
#.......#.#...#...#.....#.#...#.#.#.......#.#...#...#...#...#...#.#...#.#.#...#...#.....#...#.#.#
#.#######.#.#####.#.#####.#.###.#.#######.#.###.#.###.###.#.###.#.#.###.#.#####.###.###.#####.#.#
#.#.......#.....#.#.#.....#.#...#.#...........#.#.#...#...#...#.#...#...#.#.....#...#...#.......#
###.###########.#.#.#.#####.#.###.#.###########.###.###.#####.#.#.###.###.#.#####.###.###.#######
#...#.....#.....#.#.#.....#...#...#...#.........#...#.#.#.....#...#...#...#.........#.#...#...#.#
#.###.###.###.###.#.#.#########.#######.#######.#.###.#.#.#######.#.#################.#.###.#.#.#
#.#...#.#...#.....#.#.#.......#.........#.....#.#.#...#.#.#.....#.#.#...#...........#.#.....#...#
#.#.###.###.#.###.#.###.###.#############.#####.#.###.#.#.#.###.###.#.#.#.#########.#.#########.#
#.#...#...#.#.#.#.#.....#.#.#.............#.....#...#...#...#.#.......#...#.......#...#.........#
#.###.#.#.#.###.#.#######.#.#.###.#######.#.#####.#.#.#######.#############.###.#.#####.#########
#...#...#.#.....#.#.....#.#...#.#...#.....#...#.#.#.#.........#.....#.....#...#.#.....#.........#
#.#.#####.#######.#.###.#.#####.###.#########.#.#.#.#####.#####.###.#.###.###.#.###.#####.#####.#
#.#.....#...#.#...#.#...#.........#...#.....#...#.#.#...#.#.....#...#...#.....#...#.#.....#...#.#
#.#####.###.#.#.###.###.###.#####.###.#.#.#####.###.#.###.#.#####.#####.#########.###.#####.###.#
#.#...#...#.#...#.....#.....#...#...#...#.......#...#.....#.#...#.#.....#.......#.....#...#.#...#
#.#.#.#####.#.#######.#######.#.#.###############.#########.###.#.#.#######.###.#########.#.#.###
#.#.#.......#...#...#.......#.#...#.............#...............#.#.........#.#...#.......#.#...#
#.#.###########.#.#.#######.#######.###.#######.#.###############.###########.###.#.###.###.#####
#...#.........#.#.#.......#.....#...#...#.#.....#...#...#.#.....#.....#.......#...#...#...#.....#
#####.#.#.#####.#.#######.###.#.#.###.###.#.#######.#.#.#.#.###.#####.#.#.#.###.#####.###.#####.#
#.....#.#.#...#.#.#.....#...#.#.....#.#.........#.#.#.#...#...#.......#.#.#.#...#...#...#...#.#.#
#.#####.#.#.#.#.#.#.###.###.#########.#########.#.#.#.###.###.#########.#.#.#.###.#.#####.#.#.#.#
#.#.....#.#.#.#...#.#.....#.........#.....#.#...#...#...#...#.#...#.....#.#.#.....#.......#...#.#
#.#.#.#####.#.#######.#############.#.###.#.#.###.#####.#####.###.#.#####.###########.#########.#
#.#.#.#.....#.........#.....#.....#.#.#...#.....#.....#.....#...#.......#...........#.#.....#...#
#.#.#.#.###########.###.#.#.#.###.#.#.#.#############.#.###.###.#######.###########.#.#.###.#.###
#.#.#.#.#.....#.....#...#.#...#...#.#.#.#...#...#...#.#...#...#.....#...#.......#.#...#.#.#.#.#.#
#.#.###.#.#.#.#.#####.###.#########.###.#.#.#.#.#.#.#.#####.#.#####.###.###.###.#.#####.#.#.#.#.#
#.#.#...#.#.#.#.......#...#.......#.#...#.#.#.#.#.#...#...#.#...#.#...#.....#.#.#...#.#...#.#.#.#
#.#.#.###.#.#.#########.#.#.#####.#.#.###.#.#.#.#.#####.#.#.###.#.###.#######.#.#.#.#.###.#.#.#.#
#.#.#...#.#.#.#.....#...#.#.....#.#.#.....#...#.#...#...#.#...#.....#.#...........#...#...#...#.#
#.#.###.###.#.#.#.###.#####.#####.#.###########.###.###.#.###.#####.#.#################.#######.#
#.#...#.#...#.#.#.#...#.....#.....#...#.......#.#.#.....#...#.#.....#.......#...#.....#.#.......#
#.#.###.#.###.#.#.#.###.#####.#######.#.#####.#.#.#########.#.#.###########.#.#.#.###.#.###.###.#
#.#.......#.....#.#.........#...........#......S#.............#...........#...#.....#.......#..S#
#################################################################################################)DAY10INPUT";
  }

  static const char *descriptionPart1() {
    return "Move every robot (@) to a distinct shelter (S). Each instruction moves one robot "
           "one tile horizontally or vertically. Crystals (#) block movement, and robots "
           "cannot share a tile. Find the minimum instruction count for each blank-line-separated "
           "region and multiply those counts. The example product is 48384.";
  }

  // Hungarian assignment over the shortest-path costs. Negative costs mark unreachable pairs.
  static bool assign(const std::vector<std::vector<int>> &costs, size_t shelters, uint64_t &total) {
    const size_t robots = costs.size();
    constexpr int64_t infinity = INT64_MAX / 4;
    std::vector<int64_t> rowPotential(robots + 1), colPotential(shelters + 1);
    std::vector<size_t> owner(shelters + 1), previous(shelters + 1);
    std::vector<int64_t> slack(shelters + 1);
    std::vector<bool> used(shelters + 1);
    unsigned work = 0;
    for (size_t robot = 1; robot <= robots; ++robot) {
      std::fill(slack.begin(), slack.end(), infinity);
      std::fill(used.begin(), used.end(), false);
      owner[0] = robot;
      size_t current = 0;
      do {
        used[current] = true;
        const size_t row = owner[current];
        int64_t delta = infinity;
        size_t next = 0;
        for (size_t col = 1; col <= shelters; ++col) {
          if (++work % 4096 == 0) vTaskDelay(1);
          if (used[col]) continue;
          const int cost = costs[row - 1][col - 1];
          if (cost >= 0) {
            const int64_t reduced = cost - rowPotential[row] - colPotential[col];
            if (reduced < slack[col]) {
              slack[col] = reduced;
              previous[col] = current;
            }
          }
          if (slack[col] < delta) {
            delta = slack[col];
            next = col;
          }
        }
        if (next == 0) return false;
        for (size_t col = 0; col <= shelters; ++col) {
          if (used[col]) {
            rowPotential[owner[col]] += delta;
            colPotential[col] -= delta;
          } else if (slack[col] != infinity) {
            slack[col] -= delta;
          }
        }
        current = next;
      } while (owner[current] != 0);

      while (current != 0) {
        const size_t parent = previous[current];
        owner[current] = owner[parent];
        current = parent;
      }
    }

    total = 0;
    for (size_t col = 1; col <= shelters; ++col) {
      if (owner[col]) total += costs[owner[col] - 1][col - 1];
    }
    return true;
  }

  static bool solveRegion(const std::vector<char> &map, size_t width, uint64_t &total) {
    std::vector<size_t> robots, shelters;
    for (size_t i = 0; i < map.size(); ++i) {
      if (map[i] == '@') robots.push_back(i);
      if (map[i] == 'S') shelters.push_back(i);
    }
    if (robots.size() > shelters.size()) return false;

    std::vector<std::vector<int>> costs;
    costs.reserve(robots.size());
    std::vector<int> distance(map.size());
    std::vector<size_t> queue;
    queue.reserve(map.size());
    for (size_t start : robots) {
      std::fill(distance.begin(), distance.end(), -1);
      queue.clear();
      queue.push_back(start);
      distance[start] = 0;
      for (size_t head = 0; head < queue.size(); ++head) {
        if (head % 1024 == 1023) vTaskDelay(1);
        const size_t i = queue[head];
        const size_t x = i % width;
        auto visit = [&](size_t next) {
          if (map[next] == '#' || distance[next] >= 0) return;
          distance[next] = distance[i] + 1;
          queue.push_back(next);
        };
        if (i >= width) visit(i - width);
        if (i + width < map.size()) visit(i + width);
        if (x != 0) visit(i - 1);
        if (x + 1 < width) visit(i + 1);
      }
      costs.emplace_back();
      costs.back().reserve(shelters.size());
      for (size_t shelter : shelters) costs.back().push_back(distance[shelter]);
      vTaskDelay(1);
    }

    // Robots are interchangeable. An optimal integral route flow has no cycles.
    // Along a remaining path from an occupied surplus to an empty destination,
    // there is always an occupied-to-empty edge that can be moved next.
    return assign(costs, shelters.size(), total);
  }

  static bool solveBroadcast(const std::vector<char> &map, size_t width, uint64_t &total) {
    if (map.size() > UINT16_MAX) return false;
    using Tile = uint16_t;
    constexpr Tile unreachable = UINT16_MAX;
    std::vector<Tile> initial, queue;
    for (size_t i = 0; i < map.size(); ++i) {
      if (map[i] == '@') initial.push_back(i);
      if (map[i] == 'S') {
        queue.push_back(i);
      }
    }
    const size_t count = initial.size();
    if (count > queue.size()) return false;
    if (!count) {
      total = 0;
      return true;
    }

    auto step = [&](Tile tile, unsigned direction) -> Tile {
      size_t next = tile;
      switch (direction) {
        case 0: if (tile >= width) next -= width; break;
        case 1: if (tile % width + 1 < width) ++next; break;
        case 2: if (tile + width < map.size()) next += width; break;
        case 3: if (tile % width != 0) --next; break;
      }
      return map[next] == '#' ? tile : static_cast<Tile>(next);
    };
    // Two robots in separate components have independent movement. Encode
    // their joint positions densely so even large mazes only need one bit per state.
    if (count == 2) {
      std::vector<Tile> id(map.size(), unreachable);
      std::vector<Tile> cells;
      cells.reserve(map.size() - std::count(map.begin(), map.end(), '#'));
      cells.push_back(initial[0]);
      id[initial[0]] = 0;
      auto collect = [&](size_t head, size_t base) {
        while (head < cells.size()) {
          const Tile tile = cells[head++];
          for (unsigned direction = 0; direction < 4; ++direction) {
            const Tile next = step(tile, direction);
            if (id[next] != unreachable) continue;
            id[next] = cells.size() - base;
            cells.push_back(next);
          }
        }
      };
      collect(0, 0);
      const size_t split = cells.size();
      if (id[initial[1]] == unreachable) {
        id[initial[1]] = 0;
        cells.push_back(initial[1]);
        collect(split, split);
        const uint32_t stride = cells.size() - split;
        const uint32_t states = split * stride;
        constexpr size_t frontierLimit = 5632;
        constexpr size_t blockSize = 4096;
        if (states <= 1400000) {
          struct PackedState {
            uint8_t bytes[3];
            uint32_t get() const {
              return bytes[0] | (uint32_t(bytes[1]) << 8) | (uint32_t(bytes[2]) << 16);
            }
            void set(uint32_t value) {
              bytes[0] = value;
              bytes[1] = value >> 8;
              bytes[2] = value >> 16;
            }
          };
          const size_t seenBytes = (states + 7) / 8;
          std::vector<std::unique_ptr<uint8_t[]>> seen;
          std::unique_ptr<PackedState[]> pending(new (std::nothrow) PackedState[frontierLimit]);
          if (pending) {
            seen.resize((seenBytes + blockSize - 1) / blockSize);
            seen[0].reset(new (std::nothrow) uint8_t[std::min(blockSize, seenBytes)]());
          }
          if (pending && seen[0]) {
            size_t head = 0, tail = 1, queued = 1;
            pending[0].set(0);
            seen[0][0] = 1;
            bool overflow = false;
            uint32_t lastYield = millis();
            unsigned work = 0;
            for (size_t depth = 0; queued && !overflow; ++depth) {
              const size_t layerSize = queued;
              for (size_t i = 0; i < layerSize && !overflow; ++i) {
                if (++work % 512 == 0 && millis() - lastYield >= 20) {
                  vTaskDelay(1);
                  lastYield = millis();
                }
                const uint32_t state = pending[head].get();
                head = (head + 1) % frontierLimit;
                --queued;
                const Tile a = cells[state / stride];
                const Tile b = cells[split + state % stride];
                if (map[a] == 'S' && map[b] == 'S') {
                  total = depth;
                  return true;
                }
                for (unsigned direction = 0; direction < 4; ++direction) {
                  const uint32_t child = id[step(a, direction)] * stride + id[step(b, direction)];
                  const size_t byte = child / 8;
                  auto &block = seen[byte / blockSize];
                  if (!block) {
                    const size_t offset = (byte / blockSize) * blockSize;
                    block.reset(new (std::nothrow) uint8_t[std::min(blockSize, seenBytes - offset)]());
                    if (!block) {
                      overflow = true;
                      break;
                    }
                  }
                  uint8_t &flags = block[byte % blockSize];
                  const uint8_t bit = 1 << (child % 8);
                  if (flags & bit) continue;
                  if (queued == frontierLimit) {
                    overflow = true;
                    break;
                  }
                  flags |= bit;
                  pending[tail].set(child);
                  tail = (tail + 1) % frontierLimit;
                  ++queued;
                }
              }
            }
            if (!overflow) return false;
          }
        }
      }
    }

    std::vector<Tile> distance(map.size(), unreachable);
    for (Tile shelter : queue) distance[shelter] = 0;
    for (size_t head = 0; head < queue.size(); ++head) {
      for (unsigned direction = 0; direction < 4; ++direction) {
        const Tile next = step(queue[head], direction);
        if (distance[next] != unreachable) continue;
        distance[next] = distance[queue[head]] + 1;
        queue.push_back(next);
      }
    }
    // Every broadcast sequence also has to supply enough moves in each
    // individual direction. Reverse 0-1 BFS finds those lower bounds.
    std::vector<std::vector<Tile>> directionCosts(4);
    for (unsigned charged = 0; charged < 4; ++charged) {
      auto &cost = directionCosts[charged];
      cost.assign(map.size(), unreachable);
      std::deque<Tile> pending;
      for (Tile tile : queue) {
        if (distance[tile] != 0) break;
        cost[tile] = 0;
        pending.push_back(tile);
      }
      while (!pending.empty()) {
        const Tile tile = pending.front();
        pending.pop_front();
        for (unsigned direction = 0; direction < 4; ++direction) {
          const Tile predecessor = step(tile, (direction + 2) % 4);
          const unsigned weight = direction == charged;
          if (predecessor == tile || cost[predecessor] <= cost[tile] + weight) continue;
          cost[predecessor] = cost[tile] + weight;
          if (weight) pending.push_back(predecessor);
          else pending.push_front(predecessor);
        }
      }
      vTaskDelay(1);
    }
    // With one robot per component, each pair is a smaller exact broadcast problem.
    // Work backwards from pairs of shelters, including moves blocked by walls.
    struct PairDistances {
      unsigned first;
      unsigned second;
      size_t stride;
      std::vector<uint8_t> costs;
    };
    std::vector<PairDistances> pairs;
    std::vector<Tile> localId;
    std::vector<uint8_t> component;
    if (count == 3) {
      localId.resize(map.size());
      component.assign(map.size(), 3);
      std::vector<Tile> cells[3];
      bool separate = true;
      for (unsigned group = 0; group < 3; ++group) {
        if (component[initial[group]] != 3) {
          separate = false;
          break;
        }
        auto &tiles = cells[group];
        tiles.push_back(initial[group]);
        component[initial[group]] = group;
        for (size_t head = 0; head < tiles.size(); ++head) {
          const Tile tile = tiles[head];
          localId[tile] = head;
          for (unsigned direction = 0; direction < 4; ++direction) {
            const Tile next = step(tile, direction);
            if (component[next] != 3) continue;
            component[next] = group;
            tiles.push_back(next);
          }
          if (head % 1024 == 1023) vTaskDelay(1);
        }
      }

      if (separate) {
        std::vector<Tile> pending;
        for (unsigned a = 0; a < 3; ++a) {
          for (unsigned b = a + 1; b < 3; ++b) {
            const size_t stride = cells[b].size();
            const size_t states = cells[a].size() * stride;
            if (states > 16384) continue;
            pairs.push_back({a, b, stride, std::vector<uint8_t>(states, 255)});
            auto &cost = pairs.back().costs;
            pending.clear();
            for (Tile first : cells[a]) {
              if (map[first] != 'S') continue;
              for (Tile second : cells[b]) {
                if (map[second] != 'S') continue;
                const Tile state = localId[first] * stride + localId[second];
                cost[state] = 0;
                pending.push_back(state);
              }
            }
            for (size_t head = 0; head < pending.size(); ++head) {
              if (head % 512 == 511) vTaskDelay(1);
              const Tile state = pending[head];
              if (cost[state] == 254) continue;
              const Tile first = cells[a][state / stride];
              const Tile second = cells[b][state % stride];
              for (unsigned direction = 0; direction < 4; ++direction) {
                const unsigned reverse = (direction + 2) % 4;
                const Tile fromFirst[] = {step(first, reverse), first};
                const Tile fromSecond[] = {step(second, reverse), second};
                for (Tile x : fromFirst) {
                  if (step(x, direction) != first) continue;
                  for (Tile y : fromSecond) {
                    if (step(y, direction) != second) continue;
                    const Tile prior = localId[x] * stride + localId[y];
                    if (cost[prior] != 255) continue;
                    cost[prior] = cost[state] + 1;
                    pending.push_back(prior);
                  }
                }
              }
            }
          }
        }
      }
    }

    auto estimate = [&](const Tile *positions) -> size_t {
      Tile farthest = 0;
      Tile required[4]{};
      Tile byComponent[3]{};
      for (size_t i = 0; i < count; ++i) {
        const Tile tile = positions[i];
        if (distance[tile] == unreachable) return SIZE_MAX;
        farthest = std::max(farthest, distance[tile]);
        if (!pairs.empty()) byComponent[component[tile]] = localId[tile];
        for (unsigned direction = 0; direction < 4; ++direction) {
          required[direction] = std::max(required[direction], directionCosts[direction][tile]);
        }
      }
      size_t directionalBound = 0;
      for (Tile moves : required) directionalBound += moves;
      size_t lowerBound = std::max(static_cast<size_t>(farthest), directionalBound);
      for (const auto &pair : pairs) {
        const size_t state = byComponent[pair.first] * pair.stride + byComponent[pair.second];
        // An unfilled entry needs at least 255 broadcasts, if it is reachable.
        lowerBound = std::max(lowerBound, static_cast<size_t>(pair.costs[state]));
      }
      return lowerBound;
    };

    // Independent robots can keep their initial index throughout the search.
    // Flood each robot's component once to check whether that shortcut applies.
    bool independent = true;
    {
      std::vector<bool> visited(map.size());
      for (Tile start : initial) {
        if (visited[start]) {
          independent = false;
          break;
        }
        queue.clear();
        queue.push_back(start);
        visited[start] = true;
        for (size_t head = 0; head < queue.size(); ++head) {
          for (unsigned direction = 0; direction < 4; ++direction) {
            const Tile next = step(queue[head], direction);
            if (visited[next]) continue;
            visited[next] = true;
            queue.push_back(next);
          }
          if (head % 1024 == 1023) vTaskDelay(1);
        }
      }
    }
    std::vector<Tile>().swap(queue);
    std::vector<std::array<Tile, 4>> moves;
    if (map.size() <= 2048) moves.resize(map.size());
    for (size_t tile = 0; tile < moves.size(); ++tile) {
      if (map[tile] == '#') continue;
      for (unsigned direction = 0; direction < 4; ++direction) {
        moves[tile][direction] = step(tile, direction);
      }
      if (tile % 1024 == 1023) vTaskDelay(1);
    }
    auto move = [&](Tile tile, unsigned direction) {
      return moves.empty() ? step(tile, direction) : moves[tile][direction];
    };

    // Iterative deepening with an admissible bound: even the farthest robot
    // can advance at most one tile per broadcast.
    size_t bound = estimate(initial.data());
    if (bound == SIZE_MAX) return false;
    if (bound == 0) {
      total = 0;
      return true;
    }
    std::atomic<size_t> best{SIZE_MAX};
    auto search = [&](unsigned firstDirection, unsigned lastDirection) {
      size_t nextBound = SIZE_MAX;
      std::vector<Tile> path = initial;
      std::vector<Tile> candidate(count);
      std::vector<uint8_t> nextDirection{static_cast<uint8_t>(firstDirection)};
      const size_t cacheLimit = lastDirection - firstDirection == 4 ? 1024 : 512;
      const size_t cacheSize = std::max(size_t(1), std::min(cacheLimit, size_t(8192) / count));
      std::vector<Tile> cached(cacheSize * count);
      std::vector<uint16_t> cachedDepth(cacheSize, UINT16_MAX);
      unsigned work = 0;
      uint32_t lastYield = millis();
      while (!nextDirection.empty()) {
        if (best.load(std::memory_order_relaxed) != SIZE_MAX) break;
        if (++work % 512 == 0 && millis() - lastYield >= 20) {
          vTaskDelay(1);
          lastYield = millis();
        }
        const size_t depth = nextDirection.size() - 1;
        if (nextDirection.back() == (depth ? 4 : lastDirection)) {
          nextDirection.pop_back();
          path.resize(depth * count);
          continue;
        }
        const unsigned direction = nextDirection.back()++;
        const Tile *positions = path.data() + depth * count;
        if (independent) {
          for (size_t i = 0; i < count; ++i) candidate[i] = move(positions[i], direction);
        } else {
          std::copy(positions, positions + count, candidate.begin());
          // Move front robots first so others can follow into vacated tiles.
          for (size_t i = 0; i < count; ++i) {
            const size_t index = direction == 1 || direction == 2 ? count - 1 - i : i;
            const Tile next = move(positions[index], direction);
            if (std::find(candidate.begin(), candidate.end(), next) == candidate.end()) {
              candidate[index] = next;
            }
          }
          std::sort(candidate.begin(), candidate.end());
        }
        if (std::equal(candidate.begin(), candidate.end(), positions)) continue;
        const size_t remaining = estimate(candidate.data());
        if (remaining == SIZE_MAX) continue;
        const size_t childDepth = depth + 1;
        const size_t lowerBound = childDepth + remaining;
        if (lowerBound > bound) {
          nextBound = std::min(nextBound, lowerBound);
          continue;
        }
        if (!remaining) {
          // Earlier bounds ruled out all shorter solutions.
          best.store(childDepth, std::memory_order_relaxed);
          break;
        }

        // Hash collisions replace cache entries. Prune only on an exact state match.
        uint32_t hash = 2166136261U;
        for (Tile tile : candidate) hash = (hash ^ tile) * 16777619U;
        const size_t slot = hash % cacheSize;
        Tile *entry = cached.data() + slot * count;
        if (cachedDepth[slot] != UINT16_MAX && cachedDepth[slot] <= childDepth &&
            std::equal(candidate.begin(), candidate.end(), entry)) continue;
        bool onPath = false;
        for (size_t ancestor = 0; ancestor < path.size(); ancestor += count) {
          if (std::equal(candidate.begin(), candidate.end(), path.data() + ancestor)) {
            onPath = true;
            break;
          }
        }
        if (onPath) continue;
        cachedDepth[slot] = std::min(childDepth, size_t(UINT16_MAX));
        std::copy(candidate.begin(), candidate.end(), entry);
        path.insert(path.end(), candidate.begin(), candidate.end());
        nextDirection.push_back(0);
      }
      return nextBound;
    };

    // Split the first broadcast directions across the two cores. The map
    // and distance tables are shared read-only, with separate search paths.
    struct Worker {
      decltype(search) *run;
      SemaphoreHandle_t done;
      size_t nextBound;
    };
    SemaphoreHandle_t done = count >= 3 ? xSemaphoreCreateBinary() : nullptr;
    while (true) {
      Worker worker{&search, done, SIZE_MAX};
      const bool parallel = done && xTaskCreatePinnedToCore(
          [](void *context) {
            auto &job = *static_cast<Worker *>(context);
            const auto completion = job.done;
            job.nextBound = (*job.run)(2, 4);
            xSemaphoreGive(completion);
            vTaskDelete(nullptr);
          }, "aoc-broadcast", 3072, &worker, 1, nullptr, 1 - xPortGetCoreID()) == pdPASS;
      size_t nextBound = search(0, parallel ? 2 : 4);
      if (parallel) {
        xSemaphoreTake(done, portMAX_DELAY);
        nextBound = std::min(nextBound, worker.nextBound);
      }
      total = best.load(std::memory_order_relaxed);
      if (total != SIZE_MAX || nextBound == SIZE_MAX) {
        if (done) vSemaphoreDelete(done);
        return total != SIZE_MAX;
      }
      bound = nextBound;
    }

  }

  static void runPart1(const void *, TaskOutput &output, const String &input) {
    runRegions(output, input, solveRegion);
  }

  static void runPart2(const void *, TaskOutput &output, const String &input) {
    runRegions(output, input, solveBroadcast);
  }

  using RegionSolver = bool (*)(const std::vector<char> &, size_t, uint64_t &);
  static void runRegions(TaskOutput &output, const String &input, RegionSolver solve) {
    std::vector<char> map;
    size_t width = 0;
    unsigned region = 0;
    uint64_t product = 1;
    auto finishRegion = [&]() {
      if (map.empty()) return true;
      uint64_t steps;
      if (!solve(map, width, steps)) {
        output.println("Error: not every robot can reach a distinct shelter.");
        return false;
      }
      if (steps && product > UINT64_MAX / steps) {
        output.println("Error: instruction product exceeds the 64-bit range.");
        return false;
      }
      product *= steps;
      char summary[72];
      snprintf(summary, sizeof(summary), "Region %u: %llu instructions", ++region,
               (unsigned long long)steps);
      output.println(summary);
      map.clear();
      width = 0;
      return true;
    };

    size_t start = 0;
    while (start < input.length()) {
      size_t end = input.indexOf('\n', start);
      if (end == (size_t)-1) end = input.length();
      String line = input.substring(start, end);
      line.trim();
      start = end + 1;
      if (line.isEmpty()) {
        if (!finishRegion()) return;
        continue;
      }
      if (!width) width = line.length();
      if (line.length() != width) {
        output.println("Error: rows in a region must have the same width.");
        return;
      }
      for (size_t x = 0; x < width; ++x) {
        const char tile = line[x];
        if (tile != '#' && tile != '.' && tile != '@' && tile != 'S') {
          output.println("Error: unknown map tile.");
          return;
        }
        map.push_back(tile);
      }
    }
    if (!finishRegion()) return;
    if (!region) {
      output.println("Error: no regions found.");
      return;
    }
    char result[24];
    snprintf(result, sizeof(result), "%llu", (unsigned long long)product);
    output.println(String("Instruction product: ") + result);
  }
};
}

const Puzzle *createDay10Puzzle() {
  static const Day10Puzzle puzzle;
  return &puzzle;
}
