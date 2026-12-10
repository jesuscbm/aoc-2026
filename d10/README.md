# Day 10: Icy Expanse

Puzzle: <https://adventofcode.com/2026/day/10>

## The problem

### Part One

The input is a list of regions separated by blank lines. Each region is a grid
where each tile is one of:

- `.`: a path.
- `#`: a crystal. Robots can't move onto it.
- `@`: a robot, in its starting position (always on a path tile).
- `S`: a shelter.

One instruction moves a single robot one tile up, down, left or right. Robots
may only stand on paths or shelters, and no two robots may occupy the same
tile at the same time. For each region we need the fewest instructions that
put every robot in its own shelter.

```
###################
#@#...#@....#@....#
#.#.#.#.###.#.#####
#...#.#.#.#.#.#...#
#.#####.#.#.#.#.#.#
#....S#...#S#...#S#
###################
```

In this region the minimum is `28`: `DDDDRRRR` (8) for the left robot,
`RRRRDDDD` (8) for the middle one and `DDDDRRUURRDD` (12) for the right one.
The other two example regions need `36` and `48`, so the answer for the
example is `28 * 36 * 48 = 48384`.

**What is the product of the minimum instructions required for each region?**

### Part Two

Now instructions are sent in broadcast mode: every instruction goes to all
robots in the region at once. Each robot moves in that direction if it can,
and stays put otherwise. The goal is the fewest instructions after which every
robot is in a shelter at the same moment. Robots may reach their shelters at
different times, but a robot already in a shelter still follows any
instruction it can, so it may leave and have to come back.

For the first example region, `RRRRDLLLLDDDDRRUURRDD` gets all three robots
into shelters in `21` instructions. The other two regions need `16`
(`DDRRRRDDLLDRDRRR`) and `34` (`RRRLDLLDDDDRRDDRRRRUULLLUURRRRDDDD`), so the
answer for the example is `21 * 16 * 34 = 11424`.

**Using broadcast mode, what is the product of the minimum instructions
required for each region?**

## My approach

### Part One

**Complexity:** O(MxN) for M maps and N tiles in a map.

For part one, I just implemented Dijkstra's algorithm (which is equivalent to
BFS for this purpose). I parse the maps into bitmask representations (similar
to Day 9) and traverse using a queue from the robot's position to the shelter.

### Part Two

**Complexity:** O(M x R x N^R) in the worst case, for M maps, R robots per map
and N tiles per robot's area. In practice, the heuristic keeps the explored
states far below that.

The first step for this part was preparing to work with many robots at the
same time, instead of just one at a time. Dijkstra could be adapted to work
with this (although really slowly), but if day 9 taught me something, it is
that a good heuristic can save a lot of work, so I took a look at the inputs.
So I implemented A*, which is Dijkstra that, instead of choosing the next
cheapest node, chooses the one we expect to finish earlier (using a
heuristic).

For our purpose, the heuristic was the distance of the furthest robot from the
shelter (which is the minimum remaining distance). To get this value for every
robot position, we repurpose our BFS to fill a grid with the distance of each
point from the shelter.

The state is encoded (`Node`) as the position of the robots, the cost (number
of steps) to get to that position and the maximum distance of a robot from the
shelter. We use a priority queue ordered by `cost + maximum_distance`. Once we
are in a state, we push into this priority queue every possible move (U, D, L,
R).

A final piece was needed: using a map to store the minimum cost to get to
a state, pruning every search that takes us there in a less efficient way.
This drastically reduces the observed states. Another optimization was
tie-breaking on cost: between two states with the same
`cost + maximum_distance`, the one with the higher cost has the lower
estimate, so it is probably closer to the goal. With some finer tricks
(reserving memory up front, hashing the robots to use a hashmap, ...) I got the
execution under 200ms, but this is my slowest problem so far.
