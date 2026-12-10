# Day 9: Peaceful Parlor

Puzzle: <https://adventofcode.com/2026/day/9>

## The problem

### Part One

The input is a grid representing a damaged circuit board. Each tile is one of:

- `#`: an obstruction. No trace can pass through it.
- `.`: a damaged trace, whose shape is unknown.
- `|`, `-`: straight traces (up/down and left/right).
- `F`, `7`, `L`, `J`: corner traces (down/right, down/left, up/right and
  up/left).

Every non-obstruction tile is a trace, and every trace connects in exactly two
directions. Using that rule, we deduce the shape of as many damaged traces as
possible. Some can only have one shape (e.g. the top-left corner must be an
`F`), and each deduction can unlock others.

```
...#..         F-7#F7
......         L.....
F...F.   =>    F..JF.
L..7..         L..7..
......         F.....
...#..         L-J#LJ
```

Each trace has a base print time: `|` 2, `-` 3, `F` 5, `7` 7, `L` 11 and `J`
13. It is multiplied by the tile's position factor, `1 + row + 1000 * col`
(0-indexed). Obstructions and damaged traces we couldn't deduce add nothing.
In the example, the total print time is `290521`.

**How many microseconds would it take to print the partially-repaired
mainboard?**

### Part Two

The machine only works if every trace on the board forms a single closed
loop. Now every damaged trace has to be repaired so that all traces together
make one giant cycle. Continuing from the first example:

```
F-7#F7         F-7#F7
L.....         L7|FJ|
F..JF.   =>    FJLJFJ
L..7..         L7F7L7
F.....         FJ|L7|
L-J#LJ         L-J#LJ
```

The fully repaired board takes `662985` microseconds to print, with the same
scoring as Part One.

**How many microseconds would it take to print the fully repaired
mainboard?**

## My approach

### Part One

**Complexity:** O(N) for N = nxn

As is usual in grid problems, I solved this using a BFS. For every `.` cell, I
check the conditions that would force a trace, and then apply it. After
changing a `.` for a trace, I also unvisit any neighboring `.` and re-push
them.

### Part Two

**Complexity:** O(N²) worst case for N = nxn, as every update may walk a whole
piece of path. In practice it runs in about 0.15s.

Initially, I attempted DFS with backtracking (trying all possible combinations,
with some clever prunings). This works every time, but the complexity is
exponential and it was not feasible for the input. Instead, as is common in
AOC, I had to try some heuristics and hope the input was not evil.

After struggling and looking for hints on Reddit (I am not ashamed to admit
it), I decided to add one more (complicated) condition to my BFS. If we are
between the two ends of the same piece of path, a trace connecting them would close a
loop that skips the rest of the board. So we can discard that trace unless it
is the one that closes the full loop.

To make this work, I changed the representation. Instead of working with the
characters, I translated them into bitmasks representing what directions are
connected and which ones are blocked. This also makes the rules from Part One
easier (two blocked directions <=> the other two are open).

To add the new condition, after processing a cell with at least one connection,
I walk along the known connections in both directions until the path runs out.
Those are the two ends of its piece. If they are neighbors, the side between
them is still unknown, and the piece is smaller than the number of non-obstacle
cells, I put a wall there (on both sides) and re-push both ends.

With this rule the whole board is deduced with no guessing at all. For some
inputs, this could not be enough to fill the whole board, which is why I
started with a DFS approach.
