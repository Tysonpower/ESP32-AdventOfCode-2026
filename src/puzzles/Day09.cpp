#include "Puzzle.h"
#include <algorithm>
#include <stdio.h>
#include <vector>

namespace {
class Day9Puzzle final : public Puzzle {
public:
  Day9Puzzle() {
    const char *input = inputData();
    part1 = {"day-9-part-1", "Part 1 · Repair the Traces", descriptionPart1(), input, runPart1};
    part2 = {"day-9-part-2", "Part 2 · Single Circuit",
             "Repair every trace so the board forms one closed loop, then sum the print times. The example totals 662985 microseconds.", input, runPart2};
  }

  const char *id() const override { return "day-9"; }
  const char *title() const override { return "Day 9: Ice Cream Parlor"; }

private:
  static const char *inputData() {
    return R"DAY9INPUT(................#.7...7..#..#........-.....#..7.-.#....F....#.......#..7....F........#..#....#.....7........#..#....#..#..-.#..#....#....F.#
.L..J..||.JFJL..7..L.F.........|..7.-.J..|...F....7..JL.L...F.L.F.......J.|...|F.--........J...F.-.J|..F.L.......7......|........-.....|....
L....L...-.....F...-..#.F.L7.F.......-...JLJF....F.........7.-.-..J..#..-...|......F7...||..JL..--......#..||..L7....-.|..L..L7|.7..|F..L.F.
...7..7|..L7..7.....FJ.....J...|..7..-J..-.7....||..F.#F...J..F.....F..L.#...-...|............|.....|..|.J..|.........|..#....J.......-J...#
.|..7#|........7|.7...|F.L..L7..7#.....F..F.F.|...|..|...J..J|...|.#.-.7....#.J|..L.|.-.-.7.J|.|#F....7...|....F..|....F.......F..7F.....-..
|....-..-..L.|#......J|.#..J......J...J..L...#.|.|....|....-..F..|..F..L7..........-.#....L........-....#||........|..|.FJF..|.||..J.J#L7.7.
.L.L-.....#....J..L....L....|##..-.|.|..L.7.-.|..|.7....F..-.7....F........|L...F....-.L.....7..-7.7.-.#...7.L7.LJ.........F..||....7.-....J
.....#|F......7.-....J|.JF.....-....J.J..#.F....7.F...7F.....J..F..F.L..7LJ..J.....JL.....|....L..F....-..-...J....|.|..||#......J...|.JF.F.
...J....7#..J#....-....L7..|F.L.-..F.-....J....J.|.7.|.L.|.7F.....#........|......7..#F..|..-.JF..|F............L7.........F.F7...J.-..7.|..
..|..L7...-..-J|.-..7........F........7..|.J.L.FJ.7|..|.....|.#....F7....7..#..|......J...J..7..#L....7#|FJ...7F...-.F.-..J...|.||..--..|...
.......L.|.J..-.F..-..J.7....|.L.-.....#F........F......-.7..|.....JL.|.|.J|.JL..7..|L.J....#.J......|......-.|.#...J.#.--...|.........#.F.J
|..L..J.J.|..-.#.|L.7....7|....-...L.F......||.7|.#.7..F.#....|L7...........|.....|...7.-..#.-..|.|...|.-7||...L.................|..L.|.....
..-.-..L...........#..#.7..|L...7.|...F.#.J...|.|L.J|.....J..|...#|.--..7.JL..-..7...|.........F..|.L...-...|.JF7.7.....JF.|...L..F...J|.-.J
F.--.#..|.L.|.-J.....#.7..F...7.J..L.|.F.L.-......7...-.|.-...|....F.......---7..J....L....|.-..7|.....L.--7...|.J..#..|.....-..F...7#....-.
......F....-......#|..J....7...L..L.....|....-...-...F.|.#..L....-..F7...-.........L.-.........7..LJ..F.F..J...|...F.#|L...-...J..|.....7...
F.7..L.F.|..#F-.F.F..J..L...J...J..J|.||....#..|..-7.|..L....JL....L.LJ.L.----.F.-J...J.....F.#.J..F-J...-..|.7.|F.|........-.-.-....7F..J.7
...#..7...7......#.....F..|..-.L..-..J...|.F..7.F.#|..F7F.#.|..#.-.......7.7F...#...|..7..|..##.......|L.......L....|...L.--...7..F.J..F...|
#|...7...#..J.-J.F7.7.|L...L-.#.....-.||..L.|F........J..F.|.|..#.J.-7.7..J..-..7||......|..-...|....J...L-..L.F.J...|...#....J.......7..|..
..|...#|...|#.-.|....|....J...F.||.#.J.|L..7...F.L..J...F.|..|..F..-........#.JF......|||.F...L7.F..L.J.........F...FJ..J......F.....-.|..L.
.F...|...L...#.....7..7|..FJ...7..........|..#L.L.....F.......L7.7...7..7..|F...#....7L.....7............L-7..FJ||....JF.L.......-.-..#|....
..#...|.J#.7..L.L......|....|...|..|..|#.JL.#..#.7|F.-.....-.7..#.7.|..F.L...7..7F..7..-.7.-.L-.7F.|..7.7....|.....LJ..J....7.7.........|.7#
.L.F...L.##....L.|.F..J......|L7.....7.7.........|.L....|.-.7..7.7.........L..L...|...-.#.|..F.F.....J........L.F-...7..7|.|.J.J#.7#F.|.....
L.||F.L.L....7...|L..-7.F..L.....|.J....F....|.|..|..|.........||..|.7F-.|....F--.J......J.J.|..F..|..J.L7F.F-...F.-...7..JL..7..J...||...F.
.........J..#...F........F...JL...L....#..|.#...........7F..L....-..F...7...7FJ..#......-.F...||.7#..#.J...7......F.J.7..7...J.JF...J......#
.--..7LJ..J..JF.J#|.J|.J...J.F..|...#|L......L..F--.J||...|L-.....J|...|..F.|L.J....#.7....#F......J.........|.-J..-.7.....|......|..J|LJ...
.....J...7.7...#.........FJ...-7.||#...J||..JF-...7...|.||...J..L-..|.FJFJ........|..||.F7L..7|...7..J#.FJ.F..|..|..-.L-....L.7.....#.......
.F.F.F.L..|...L7L....|.||..|.7..............7....-..L.....|...7...J.......|..|..-...|.|....JF...FJ...7.J.-...J..L..-.#.7...J..L.-7#.7.7.....
..L.L.#......JF...-.L.L...J||..7......|...-..#.L-.#..FJ.||.#F7.|.-.-7|FJF...J.J......|..F.|#..L..##...J....-...|...-J....|L.J......J.#.F7|..
#..#....L...F..#.-...-..-.....-.L..|.7.J....F7.....7|.7|..L7..|.#.7........F....F..7|....F......L....-.|#....-.......J.....#..#F.7L..-...JF7
......L-..-..|..F.F.#..7...|....-.7.#.7.-.....FJ.7|.|F...|...|.L.......L-.7.#.-......J......||....L-J....F7L..LJF.F7F......7.L..FJ..F.......
...F....--..-.FJ...L.......|F.-.....-..L-..-J...7..L..FJ|..7....LJ.F.....#...|.J...|F.J..7.-...F-......FJ...#........L....F...J....F.#L...7.
.|.J.7.L.--.......|..#.........|L-.-..|.........J|L.............F.JL..F....F..|#.J|....7F....J||..|.J...#L...JL.-.-.7..#L..#|..JLJ..F..--7.J
|.#.....#....L.-7.J|##F-.F....|..7...|.L...7L.L-...7.L-.|..|.L...#..|..7F-7.#..7....|.7....J|........L......J..-..........-...7....#........
...JL.....L.-....F...F....#..#.L...L..|..|...F....-.|..F...........LJ...........F.|....|F.....F..J........L...#.-.-7F..||..-.....7F.|F.J....
..J.-........L.LJ........7..F.J.7|L....|L...|.|..|....|....|F.|..|.....F7L.|.7|#.7|.....|...7...J...7.-J.7.J.-..7.-.L.|..7..|L.-...L.|..F-.#
......F.LJ.........F7#F...J..-.J....L.J............L.F.|.||..|...L.|.7F..F..7.|.-..|.J.7...F..|L...7|...|...-..F.L..7..JF..L.....-..F.....L.
F.LJ......L...F-J.......J.....#..|.....7|..|LJL.#.....#...J#..|.....J.|...##...L.F.L..F.........J....|...F....-.F7.-.....#|...L...#.....7...
.......J|...L....|F..L....#.....7.-..--.|||....-..JL7...--...F...F...J...L7.J|.........F-.LJ|FJ|..|L...F-...-..........|F..L.....L..--.-..L7
.7.|.....--..J.7.......F.L.J.....F..-..#...F7....#....F.-..L7.F...#.7..#L...F..L..L..|..........J|L..|.....F.7.J#F.L-.7..L...-J.F-JF.7..#|..
..L..J.JF.....J.JF...|....7..|.7F.F..7..-7..|..F.........#.-....-..-.|#..|.|.F......|..#.F.F7FJ#........-........||.-.J.-.-...#...#.F..|F..7
...........L.F.7.....J|#.-.L.....#..#.--7..||...F..7F.F-....7.7...L.FJ..L...|..J|F.|....J......7......7....J....J...........J............F-J
..|..L..JF7...7..F....L..F..J.J.J....7....|..L...|......#L.......-....L...|.J.|.....|.7|....J...F.|.J..F7.J..L.|.J.|.#.7..L....|.-.F-..-7...
L-.F-.JF.......#F...7..F7..|..F-..-...|L-7...F.F...-......|...|.-.J.F...-......L.|.|.F....JF.L.7.F....L.....L.-.....|.J...F-.F..F....-..L-..
.....7..F..|.JL..7...........|....7..J.....JL.#.-..F....-..|.J.......7L..F...#F...L.L.#.J.....FJ..#L---.-.-...7#FJL..J.7L...-.L..7..-.7...-.
..|.|.J#.F.J...J#L..7.J|F..-..J.......JL.7...7.-..|.#..L....-..F.FJ|..F...|.7..F.........-J.7..F-......-7..-.|.......-JL...|........-7......
.J.|.F..........#..|.....F7....F--...F7.....J...7..J.....L7...|..L.....LJ..F.L......J..F...F....-....--..J..#..J..F.......L...L..-7..J.7#L.#
....|..L-.J.-.J...FJ#..#..L.||..#..-......7..7......JL.|#...#F.|.FJ#....FJL...JL7.L-..J..F..#.JF.-J.-..J.......7....7.--.|.7.J..............
#.7.J#.-...F..-..7....-..J....#...-..F...|...J...7..7...7.....F.|..7.......#.F......|..FJ..|.-.....-..-...-.7F....L.....#L..L-...J.J.F-.--.J
.7L..--.J.|.7.-J|.JL-..|#...-...L..-...L..L.L.L......|.7..-7.F.#..F.#.|...J..||L..-..#..##L.L..F..J..#.-.L....7.J..#..-....|....F..-J..#....
.......-................7......-.....JL.-..-..-..7L.L.#.F.-..|F....-....L7..F......FJ.7..#......F7....L.L.-....-..|.-..-.....#.-.F.......F.J
|.J.7L.7....|.J#.J.J..F7.--.-.---.--...-..--J......F.F-....F...|.7..J......7..|....J.J..|...J|F...J.7..J.-...|...7............J...#L..7L7...
...|......L-............7..F....F...7.7....-..L.L......7F.....7.F......F..7.7..F.J..J..7.L.-....F..J.7..J.-.....|.F..LJ#.7.F.L7..7......||..
.-..#.-.-.#.-..JF.|.|.F.....#..L.....|....-.7..L..7F.|.|....L..|...7|...7|.#....F....J.JL...JL.........F...7#.7.JL.L....#.J.L..L..JLJ......|
|......-.L.....-.#.|...7...L.7.....7#.LJ..-.....J#..#...7F.J.7||..|....7.....L.7.........F.-..L.-.-J.-J.-.J..J..-.#..L7......F..--..-.L.-..J
...FJ#....F.|.L.F.J...#...J.-..F.F...J....-.|.-....-.L......J....F.||.|.F...|...F...JF..||..-..-.-.....#....-.......L.|.J..#|.....7F...F.-..
LJ....J..J.|.....-7.F-..7.....L...F.-..F...#...-.|..J......7..F...#....|..|#..||..JL.......7..|....|FJ...-.#.7...J........#..F...-...-..F--J
...7.-..7.J|||........L..#F.J.F.F....|...J..--.--.......J...J#.F.L-.....||...7..F....-J|..F.|..L..7...7L--.....-...|..|L-7....F...-.L7.J....
.-.|.-.-..7..L.L.-.J...........L......-...7....-...J..F...L.F.|....J.7.7|.F-7L7F.L.F....L..-.#.....J.7....7.F.-.J||....F..|F...||F......--.J
F.....-..F.F......-.J...7F-JL.-....---..-7..-.-.#F..#..L.....|....-.F..|.L.#......7|..F..........#....7.7...|..#..|FJF..#.J.....J.--........
.-...-.7..#L.....L.-.J##..#.-.--.-.............J..F...7..F.F..7...-J....L...J....-...|.-..--.-.....-.....L.....7.......7...7.-...F...F..F-..
..J......|..-.-J.-.......|.....--..-..JF..7F.-..JF...F..|....-..7...-.|...L-..L-..7|..F.F.....-..J..#..7........-JL.|..L..J.....L..7||.....7
.......|..L.---.-...L..|..L.|F....-.J....J..7.--..#L..-....J.....F.|.7.|L...-..F7#..F..|..|F7...L..|..F..7..L..F...........|L--..#|.........
.-.-JL...J.....7.J...|...F....-....-...7F.J#....F.#..F..-.-..-J.....|....F.L.....-.-..JLJ.....#..F...L....7..7..#|.|F..7..JL...7.7.|F.-.7.7#
........F....J..L..7...F.....F..J.-..-J..F..J......|..|..-.-.......|.F..J|..7..7.....F7....7.7.7L.L...-....L..#.......7..J...J#.7......7....
F-...-.L.L.J...L.#F..J..L-.|FJ.-....-...#.F7.7....L..#..-.7...J.|.7.|L.....F..7....#......7...|..7.J...7.-.-JL..||..-..L-......7..--.J#.-...
|F..-.7.....LJ....J....F......-.-.J.--7.-...|...|......#..L..-..L-.L...--.....|.-...F7F--..-7....L...L7..-.F..F.......L..F..7F7L-.-....F..-7
|.F..#..L.#L..J.F7F.||..L.|.7F.-....F..-.....L...|L-...-.L..-..-...F7.....7|.7.|FJ.|||..FJ..L--.-.-.F..--...F...7..-..7#.........F.J|...F...
...7..F......-.L...#..F..-JF...-.-.-J...L.F7....F....7..-....7..-.J..#L..-..7.|.|.J..L...7..F....7...|F....7L.-7..L..|..7.-..JL...-........7
.7#.......J.J.....-.7#......#.7...7..L.|.-....J|.FJ.|.|....7|.JF.-..L......7...J.J.7...F.|....J.J.J.....F7......|L.-..|||...-......-..L.F..J
.....|.F...F.L7L.-.7..-.-........7.J..7....F......7..|...L...F.......||.#F...F......J#..|.|..F.....7..#L....-J.-....7.L..7...-....L.#....-..
|..L........L........L.....7L...#L...7..-.|...L.L-..7..7..7F7..|.#..L.....|F...7.--...#.....7.#L..7..7..-.-.F.#....|.|..-...-.F.L.-...#.F--.
L.-..L.7.-..#..F...JL.F..|..#L.....F..#.-...7L.--.#..L...7......L.J..#...7.L..-.....7.....-J..F....|..L7..F..L..|...L.....|F.....-.F..7....#
...#......#..#|...F-.L..J.J....--....-...J.J.--.-...L..-..LJLJ.-.-....7F..L.....F--..L.F.F.....F.7L..F.|....-.J.|..-.--......-......-7...|..
L....J|.J......7.7.7|......LJ.#.......J|.--....F....F-...L...........-..|....-....7.-...#.....7.#..7..|....JF.#|..|......7|L--..J.J.....#...
...7.7....F.7.#.|.7..|.J|.....-.F..7F.-....J....7L.....-.7..#|F.F.J.J..|.#.J..F..-.L7.L..7LJ.J...--..J...J......L...L.F.......J...7.7F...JL7
L.J...7.J..F..-..#.JL...J..#L7.7..|....7..L-J.7#...F....-..J...........||.........7.....||.-...J|..F.F--...7..F-...F.7L.J..|#..|F..F....|.-.
.-.7.......JF-.F..7......F.......L..7|#......7..J.....F.#F-.L7.....|.||...|..F.-7..L7|....|..|...J..L.#.-....|.7|...#....-7...L...7...7....7
..7..--.L-...#L.#|..-.....#|.F--...JL...-..J#..-.J..F..|....#.-.J.|....||..#..#..|...||.7L.|..J...-..F.L......F........L-...J.F.J..7.7L...7.
F-.....-..J.F.....|..7L..-........-...JF7.....F.F.F..||.|..F.F..7|...J............#F..J...7....-.-...||.-.-J...7|F.-..L-.L.F...F....#.....||
L7.7.-...F.J.-...F.....#..-..7.||F.-.|..L-.|........J....L..|.........|....J..--....|..J...J....-.-J........L........-....J..F..|..F.|.....J
..|....7........-...|F......-.....F...|.....L-J.-.-..--.-.-...7|.J.7...-J.-.....#..|..F...7#.7L..-.-.7L-....--.FJF.-.....#..|.......L..-....
L7...L7|#.J.JLJ..#....-.LJ.......F.F.7..F..---.....F...F...F....-....-......#FJ.....F..F.J.F...7F.#.....-.|.....7L-......-.L..J...7.7.....7.
..L.....-J.-.......F.-.-..-7L.....#.7.-..-....F7..J.F....7....L...JL7..J.-.7....L.-..|.|..L.F.7.....|F--.....7F..-.J....F.F...........L....|
...J|.7......|F.F7....F.|.....|L.-......7..F....JL.....F....F...JL...J....-.L7.--.F.-.|....-J#.--.|...--..7FJ..L-..7..L7....JL.-.-7..F.#LJ..
LJ...J..#.|...........J..-.#.|.....J#....|...F.-......7..-..JF.#..#...J............7.7.F......#..J..|#.-.....-....7.7...L.7........J......-7
....-.#F7..#.J#L..7L.....F-.L.#.7L-..JFJ...J.|..7F.|#..J..|L..L.....|#....|.7..L.##L.L...L......F..J....-.-JL...L7.....J....|.|.J...--.J....
..7..|...-7...#.-.....J......#.JL-.-..L.....|...J.-.....-...JL.|.|L.|..|.F.#......F.#..#...-7.L-...F-7F......7|....L.|..||........|L-.#...-7
.|....L-....F......-.-..F7.F........7........F..F..#...#..7..7...L...|....7.J.J.-J....|..7....#..-..FJ.#L7.7#..-7#..J.J|.....L7.......-....J
|...J...J....7.-....-.J...J.-.F.|....#..L...|..F.F...|...F.|..L.-..........|........J..L...-....F.....|......|....-.....|.|.....|..-JF.F....
..L...7.7.7.7.-..F.L...7F-...7.#.J..-.#L.-.#L....L-...FJ.|#..F.#..|..L..7.-...-...|......|#..L.F.#L.#..L....J...F7...-.|.....L.|.J.....L.J.J
F-...|.|...J.F..L....|.....|#..F-..F-J.-..-......F.-.|..JL7.|....L..J.-..F.F-...|...F.L-........F.....7..-.J#|.....|L.#.|.L.7...-.-..||.....
...-..L.|L..L.#.....-....L7|..7..7...-J....J...L7.7..|.-.....J.L-......|L......-..|.|.F.||.7.#..||L..J....#....L.L....7......L.....||...FJ..
F-..J..#..-..7.7F7...-J.#.....|.7....F...7..|....7...|L.#F....|..#L.......JL.|.......|..|.#..F.-....-.--....L-.......F.....L7.J|.....J.J...#
........7...J...||..7..|.J..F....F.L..-...||....#.7F..7.-.|.J.|.|...7...J......#..-.F....L.-..-..7.F..-...-.--J..J.|L.#.7.7.....-.|.....J.##
...|..#||..F.F7L...|...|L..F.....|L.7..F-....F.J..|.#F.F...#.....||F.F.|F.J|.-..-.-..#..|....F.....JF...----......J.--...#|.F..F.J..7.|..L.#
L.||.|...7..L.....7..JL.#F..-...L.....L...JF7...J..L....#F..J..|.........7..#.7L.-.F..J..|F.7.L.-J...7..#...--.-.-.--.J.L..J..L.F.|..|......
.-.....-..F...-.|F........|F.......L-..F.....7|...-.|||....|..#..-...F....|F....#...7.....|FJL.F......#F..L...............#...-....|||...|..
...JF....L.|L.......|.L.-..L.-.J#.....L...L.#..F.....J..|....#.....L-.|..7...|......J#F..L....L.F.-.F...|...J.7F.F..|..FJF...-....L.L.....L.
#.J.......7.-.7F...F..-.....-...-.-J#......#..#|..7.-.F-...7L7.|..|......|.|.........F.||..J|.7#.-...7LJ.--7.JL...F-..J...LJ.........#.J.J..
#..L..F..|.7.....7F.F...F..-.-.-.-..#F.L.-...L...-J|....7||.-.|.|...-..|.....|.L................-.|.-...-......7.7|.-...7....7F7.JLJ....J..#
....#F..-.#..|F....-.LJ..LJ.....#..L7.L....J..JL....L.7F.....#............L.|...L-.7|F.L.F..|.7L.|.....F.F.L.-.L...L.-.#..|.7...F...--.|.J##
....-.F....-..|F.|..#...#..L--..-....|....L..#....#.....#|....L.....#F..-..7|..J......7.-..J.F....F.....L...F....-.-.-J..#...|...7|...7....#
L....7....7..7..7L..7..|......L-...J#...7F7....L.....L7L..LJF...F.L.7..#.7#.......L.|#.L.-....7L.|...7.7....|L--.......JL.7.J...F...7...F...
....-...F.........F..-..L...J........||.......L7|......F.|.........-.|.....|.|..||....J...J....#..|..|#L............J.7......|......|.7.....
...F.F.F..J..-..#L.....|.....--.7.......||.||.....||..||#|...L..|...#..L-.....|#....F-.......|F.|....|..#.7.7|....L..J.|#..|...L-J.......7F.
F.L...#L-..J#.....---...J.-....#.J#..|.J......L.|.......7...|.....|..|..F.|||...||....7.J|..|..|..||..|..J....-....||.J..J....#..#.J.J#L-..|
|L...7#..F-.....F-.--.-....7LJ.....-.L..J..||..7..|.F.|#.|.|...J|..FJ..|...........7.|...J..|F..|....|.L....|...L....|..F.7.......#...#...J.
L...7......---.-..-...-J|...F..F..7.....F.||...||.....L.|....|L7.L.|.....JF.J..|||..|L.....L...7.|L7..L.7L.|..F..-..7.||.7....-....J....F7..
.....LJF.7.#.7..#L.-.....|.7.F...|..|.7..#...|...|..#L.|..|.|....-7..L.#........|..FJ..||....J|.|............-..-....|..7..#.-..7#L.L.J....#
.L.-....#L.F.....-....J|#L..J..|L..|.7..L..-....|.--.........J......-.F..F7...|.....7.|.||.F-..|.#.|#..|.-.7F..L.-.-.....7..L.F-...J..7..--.
.......J..7.--7.-.|.-...7........#.J#.|..|.....#|...J...|..F-..J..#.....7...#|....|..|.|......-...J..7#|..7..#L-.....L.J#..J....7....#L.-...
#..F.7...7.#.......-.......7..F............J|F.F.|...7.......7..7.-..--....-...JL-..7.L.LJ.J...FJL..F....-.#..--.........|.F...7...|#......#
....7.........-7L.7...7|#.7..F.|F.F.L...L.F...#|..#....|L...|..F.F....FJL.7..L....-..L....#..-........L..-...F.7.7..|..F...|F.#..7...JL..7..
.-.#L..F..7.-......|.|.....#..7..|.-...L.#..7L...F.J.....#.F..|...|....-...L-.#.-7....-.F..JF..F..J|......F.7........L..F.#....-..J.J..F..J.
F.....J...|.7..F.-.....J...-...||...-.L.|.-..FJ.|.-.........#.J#|..7.|..F.|.........|#...#L.....7....#.7...#.FJF.F..F.-....L.F...F.....J|.-J
...L--.....F.......|F...-.F.7.7....F..-..L.F...|...J.....JF..--.....|....#LJ..7.L.......J..J||....-...7|.|....-...|..-.-.FJ.......F.|....|..
|.......J.......J.7....F..|F...|..7.7F.FJ....FJ..L7...J..#..7..F7..|..L.F...J.|..||.|.......J........F......F....J......7..|..-J.....|F.L..|
....7.||...|...|...|F...F...7.#....#...J#..|...||........--......|#.J....F.L...F.....#...7.|F.|..|......|.|..L.|F..-..J#.-...7..||#....-....
..L.....L.7.7.J...J....|.....|.JL...JL...F....|..|F7.F.|.-.-...|.....-.F7..--.|.#.J.J..J...|.7.-7.7....|..L.-.....L.....-.-.F........-..-.|.
...-7.#..#...#..|L.|F.....7.-.|...|F..-...-.#...J.....F.F7.-.|||..F.|....F.....L.#......|...#.F..#L.|...|.F-...||.7..F7F...7.7..7.7FJ.7..#..
.-........J......#|.....|..#.....#..|..-.7....L.....|..#.....|.....#...||...J#..........|..|F..#...-..J||....L...#.......J#.7.J.|.........||
...7.7F..F.F.|#L...|..|#..F...F...-..F..7...F..7..L-.#..|F....-7.7......L7....#.7L7.|....F....L-.|L...F..|..|.J...-.L.--...7.7...|..7....L..
F.|....7..|.....FJF..7L.....-..|.-.|..L.....|.|.|.-....L..F.J...F..J..LJ..L..J........F.|.......7|...|.7...FJL.7#L-..F...-..7...|L...JL....|
...#.J...J..L.|..-.F..FJ..|F....L....L..|.J....|....F.7..........7..7..-.F....J.L..7...|.#.....J.|..F.F..-...F...-.F..#.L...........F....|..
.|.....#..-..7....#....7.JL..|.J...J.F7...F.|F-.|..|....|.||.J.J#..-..F-7....F.............|F...J..|.#L7F...|.|.-.|..L....F...L..-.-..7.|...
.|.F.L......7...J.---..J#.......L-...J.|.J|....F.L..7...J|.......|..7....7.7|.|F.F.|..#LJ|........J.....||...J.J#......|.7..7F..-....|..||..
....L7FJ..J|.7...7....L....7.J#....J..L.#....F..#..#|..|....L..JL.F-....#....J...JL..J.....7....|..F.L....L.-...7.J...7.-.L...|..7..L.|..|..
|.7#........#L..|...J....L.....FJL-...--.....L7.FJL...#..7.|..F.....FJ|.-J..#.J.-.....JF.FJ..#..||....F.||...7F7.-.....-.....|.F..|....|..LJ
..|...7..L........F.--J...........7F.F..JFJ.-......F.L..F....F.|..7.......FJ...7..FJ.-7....#..-...L.FJ.7.......|F....JF..7F.|....|.-..L.|...
#L.....7..#.-.LJ.......L.|..L..J.#..........F.F..F.|L.|..-7...#.L.....|.-...L7|..L......|...J..F.F.7..7.|..|L.7...F7...L...#.J..|..-7..#....
...J....7..F-J....J..J..7....J..J.JL.#..L....7....F.....7....|....LJ.7.L....#.....#..-.....J..|...7.7F........JL.L....L..--...L......J...J|#
L.7.7..#.-J..7.....|F..|.|..J.-..J...-.#..|......F.#L.....F...L7......|.-.L..J.|....-..|||L.|#.J...#.L.-...|....|..7.|..-..F....-.#...7|....
.....L......-.|......7F......L........L..7.7.7L..|F....J.|..7|..F.J|..J..........F...7F....|.....L7.J....|.......|#.|....FJ.............#...
.L.|.F.L..7..7..|..L...7.|.....L.|L.7.F.#.F.#L.||..7F....|||..L..#......J.|..L.7#......F...|.|.7..|..L.|..|.L7..|..........L.|....7.--.-...#
.7....F.-.J..|.|..J..|F.L..J..F........#.J...-.|..#L..|.....|...L....|.-.......L.F..L.....F...|....#.....|.....J.7L7##|L-.......L....7..|...
F..-...7....J....|.J#.L7.-...F...7.L7.L...|.7....|..-....||.L..F.L7...#..|...|.-J..J...||..F..|L..J...#L...|.-..7........J....|F.#..#L....-.
......#.|..L.7.--....|....-...#.7......J.J..J..|..|F.7|................|..|F7....#.7.7|.....#.....7.....#||.F...J#..JL7|...7.7.....#.7..-...
..J.7...J.7.-.....F....#....L....|.L..|.JF.L.|..|..|....|..#L...7.|#.FJ......7......#...|.-....-...#..-......#....L.#...J...#....7....J.....
......L....|..---..||.-.J.7...7.|.|..||.....J|.-.|........J........7.....L.-..F.F.....|..|......J..-.-....L-.7..7..F.......-..|.|..7...L.-J.
#....-....L........L................#....#..........#..#..#.....#......#....J......#.......#..#.........#...-..........#....J........#......)DAY9INPUT";
  }

  static const char *descriptionPart1() {
    return R"DAY9DESC(Repair the damaged traces on the circuit board. Each trace connects in exactly two directions, and neighboring tiles must agree on their shared connection. The board edge and obstructions block connections.

Keep applying these rules until no more trace shapes can be deduced. The base print times for |, -, F, 7, L, and J are 2, 3, 5, 7, 11, and 13 microseconds respectively.

Multiply each known trace's base time by 1 + row + 1000 * column, with rows and columns starting at zero, then sum the results. The example totals 290521 microseconds.)DAY9DESC";
  }

  static void runPart1(const void *, TaskOutput &output, const String &input) {
    repair(output, input, false);
  }

  static void runPart2(const void *, TaskOutput &output, const String &input) {
    repair(output, input, true);
  }

  static void repair(TaskOutput &output, const String &input, bool fullRepair) {
    constexpr char shapes[] = "|-F7LJ#";
    // Connection bits are north, east, south, and west.
    constexpr uint8_t connections[] = {5, 10, 6, 12, 3, 9, 0};
    constexpr uint8_t costs[] = {2, 3, 5, 7, 11, 13, 0};
    constexpr uint8_t obstruction = 1 << 6;
    std::vector<uint8_t> board;
    size_t width = 0;
    size_t cursor = 0;
    while (cursor < input.length()) {
      size_t end = input.indexOf('\n', cursor);
      if (end == (size_t)-1) end = input.length();
      String line = input.substring(cursor, end);
      line.trim();
      cursor = end + 1;
      if (line.isEmpty()) continue;
      if (!width) width = line.length();
      if (line.length() != width) {
        output.println("Error: board rows must have the same width.");
        return;
      }
      for (size_t x = 0; x < width; ++x) {
        const char tile = line[x];
        if (tile == '.') {
          board.push_back(0x3f);
          continue;
        }
        unsigned shape = 0;
        while (shape < 7 && shapes[shape] != tile) ++shape;
        if (shape == 7) {
          output.println("Error: unknown board tile.");
          return;
        }
        board.push_back(1 << shape);
      }
    }
    if (board.empty()) {
      output.println("Error: the board is empty.");
      return;
    }

    uint8_t opens[4]{};
    for (unsigned direction = 0; direction < 4; ++direction) {
      for (unsigned shape = 0; shape < 6; ++shape) {
        if (connections[shape] & (1 << direction)) opens[direction] |= 1 << shape;
      }
    }
    const size_t height = board.size() / width;
    output.println("Deducing trace shapes from their neighboring tiles...");
    std::vector<uint32_t> trail;
    bool recording = false;
    uint32_t lastYield = millis();
    auto yieldIfNeeded = [&]() {
      if (millis() - lastYield < 20) return;
      vTaskDelay(1);
      lastYield = millis();
    };
    auto changeTile = [&](size_t tile, uint8_t mask) {
      if (recording) trail.push_back((static_cast<uint32_t>(tile) << 7) | board[tile]);
      board[tile] = mask;
    };
    auto propagate = [&]() {
      bool changed;
      do {
        changed = false;
        for (size_t i = 0; i < board.size(); ++i) {
          if (i % 1024 == 1023) yieldIfNeeded();
          const size_t x = i % width;
          const size_t y = i / width;
          const uint8_t neighbors[] = {
            y > 0 ? board[i - width] : obstruction,
            x + 1 < width ? board[i + 1] : obstruction,
            y + 1 < height ? board[i + width] : obstruction,
            x > 0 ? board[i - 1] : obstruction
          };
          uint8_t remaining = board[i];
          for (unsigned direction = 0; direction < 4; ++direction) {
            const uint8_t opposite = opens[(direction + 2) % 4];
            if (!(neighbors[direction] & opposite)) remaining &= ~opens[direction];
            if (!(neighbors[direction] & ~opposite)) remaining &= opens[direction];
          }
          if (!remaining) return false;
          if (remaining != board[i]) {
            changeTile(i, remaining);
            changed = true;
          }
        }
      } while (changed);

      return true;
    };
    if (!propagate()) {
      output.println("Error: incompatible trace connections.");
      return;
    }

    if (fullRepair) {
      if (board.size() > UINT16_MAX) {
        output.println("Error: board is too large for full repair.");
        return;
      }
      size_t first = 0;
      while (first < board.size() && board[first] == obstruction) ++first;
      if (first == board.size()) {
        output.println("Error: the board contains no traces.");
        return;
      }
      size_t traceCount = 0;
      for (uint8_t tile : board) {
        if (tile != obstruction) ++traceCount;
      }
      std::vector<bool> visited(board.size());
      std::vector<uint8_t> forced(board.size());
      auto propagateCircuit = [&]() {
        bool removed;
        do {
          if (!propagate()) return false;
          std::fill(visited.begin(), visited.end(), false);
          for (size_t i = 0; i < board.size(); ++i) {
            forced[i] = 0;
            for (unsigned direction = 0; direction < 4; ++direction) {
              if (!(board[i] & ~opens[direction])) forced[i] |= 1 << direction;
            }
            if (i % 1024 == 1023) yieldIfNeeded();
          }

          removed = false;
          // Walk paths from endpoints first, then check any remaining cycles.
          for (unsigned degree : {1U, 2U}) {
            for (size_t start = 0; start < board.size(); ++start) {
              if (start % 1024 == 1023) yieldIfNeeded();
              if (visited[start] || __builtin_popcount(forced[start]) != degree) continue;
              size_t current = start;
              size_t pathLength = 0;
              unsigned incoming = 4;
              do {
                visited[current] = true;
                if (++pathLength % 1024 == 0) yieldIfNeeded();
                unsigned exits = forced[current];
                if (incoming < 4) exits &= ~(1U << incoming);
                if (!exits) break;
                const unsigned direction = __builtin_ctz(exits);
                const size_t neighbors[] = {current - width, current + 1, current + width, current - 1};
                current = neighbors[direction];
                incoming = (direction + 2) % 4;
              } while (current != start);

              if (pathLength == traceCount) continue;
              if (current == start) return false;
              const size_t neighbors[] = {start - width, start + 1, start + width, start - 1};
              for (unsigned direction = 0; direction < 4; ++direction) {
                if (!(board[start] & opens[direction]) || neighbors[direction] != current) continue;
                const uint8_t remaining = board[start] & ~opens[direction];
                if (!remaining) return false;
                changeTile(start, remaining);
                removed = true;
              }
            }
          }
        } while (removed);
        return true;
      };
      std::vector<uint16_t> reachable;
      reachable.reserve(traceCount);
      auto canConnect = [&]() {
        std::fill(visited.begin(), visited.end(), false);
        reachable.clear();
        reachable.push_back(static_cast<uint16_t>(first));
        visited[first] = true;
        for (size_t head = 0; head < reachable.size(); ++head) {
          if (head % 1024 == 1023) yieldIfNeeded();
          const size_t i = reachable[head];
          // Propagation has already removed connections that leave the board.
          const size_t neighbors[] = {i - width, i + 1, i + width, i - 1};
          for (unsigned direction = 0; direction < 4; ++direction) {
            if (!(board[i] & opens[direction])) continue;
            const size_t next = neighbors[direction];
            if (visited[next]) continue;
            visited[next] = true;
            reachable.push_back(static_cast<uint16_t>(next));
          }
        }
        // With singleton masks, this checks the actual loop.
        return reachable.size() == traceCount;
      };

      struct Choice {
        size_t checkpoint;
        uint16_t tile;
        uint8_t options;
      };
      std::vector<Choice> choices;
      bool viable = propagateCircuit();
      recording = true;
      while (true) {
        if (viable && canConnect()) {
          size_t selected = board.size();
          unsigned fewest = 7;
          for (size_t i = 0; i < board.size(); ++i) {
            const unsigned options = __builtin_popcount(board[i]);
            if (options > 1 && options < fewest) {
              selected = i;
              fewest = options;
              if (fewest == 2) break;
            }
          }
          if (selected == board.size()) break;
          choices.push_back({trail.size(), static_cast<uint16_t>(selected), board[selected]});
        }

        while (!choices.empty()) {
          Choice &choice = choices.back();
          while (trail.size() > choice.checkpoint) {
            const uint32_t entry = trail.back();
            trail.pop_back();
            board[entry >> 7] = entry & 0x7f;
          }
          if (choice.options) break;
          choices.pop_back();
        }
        if (choices.empty()) {
          output.println("Error: no single closed circuit can be formed.");
          return;
        }

        Choice &choice = choices.back();
        const uint8_t option = choice.options & -static_cast<int>(choice.options);
        choice.options &= ~option;
        changeTile(choice.tile, option);
        viable = propagateCircuit();
        yieldIfNeeded();
      }
    }

    uint64_t total = 0;
    for (size_t i = 0; i < board.size(); ++i) {
      for (unsigned shape = 0; shape < 6; ++shape) {
        if (board[i] == (1 << shape)) {
          total += costs[shape] * (1 + i / width + 1000ULL * (i % width));
          break;
        }
      }
    }
    char result[24];
    snprintf(result, sizeof(result), "%llu", (unsigned long long)total);
    output.println(String("Print time in microseconds: ") + result);
  }
};
}

const Puzzle *createDay09Puzzle() {
  static const Day9Puzzle puzzle;
  return &puzzle;
}
