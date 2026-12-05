# Day 3: Foggy Forest

Puzzle: <https://adventofcode.com/2026/day/3>

## The problem

### Part One

The input is a grid of trees (`#`) and open ground (`.`). Count every
axis-aligned square, of any size, whose four corners are all trees.

For example, a 5x5 grid made entirely of trees contains 30 such squares.

**How many squares does the map contain?**

### Part Two

The squares don't have to be grid-aligned any more: count squares at **any
rotation** whose four corners are trees. For example, each of these contains
exactly one square:

```
#...#   .#...   ..#..
.....   ....#   .....
.....   .....   #...#
.....   #....   .....
#...#   ...#.   ..#..
```

A 7x7 grid made entirely of trees now contains 196 squares.

**Allowing for rotated squares, how many squares does the map contain?**

## My approach

### Part One

**Complexity:** O(n³) for an n×n map.

Brute force. For every cell, if it holds a tree, we check the squares of all possible side
lengths that have that cell as their upper left corner. To do this, once we are
on a tree:

For each side length, we check if the corners of the hypothetical square fall
on trees, and in that case we have a square. Depending on the sparsity, just
storing the columns and the rows that contain trees can be more efficient and
allow a very similar approach.

### Part Two

**Complexity:** O(n⁴) for an n×n map.

Deciding what a rotated square exactly means on a grid is the complicated part
here. To understand it, look at the drawing:

```
#####   ..#..   xx#.x
#...#   .....   ....x
#...#   #...#   #...#
#...#   .....   x....
#####   ..#..   x.#xx
```

Rotated squares are inscribed inside a bigger square (the first square),
meaning their corners fall on the sides. Not only that, they must fall with a
constant "skew". In the third picture, we see the skew of the second square is
two (two x's from the top left corner of the big square to the top corner of
the inscribed one, same from top right to right corner, bottom right to bottom,
and bottom left to left).

Now, in our brute force from part one, apart from looking at the corners of the
hypothetical squares, we also look at the corners for all possible skews.
