# Day 6: Obscured Airfield

Puzzle: <https://adventofcode.com/2026/day/6>

## The problem

### Part One

The input describes a square grid of lights, each one wired to its orthogonal
neighbours, but the lines are shuffled and the IDs are arbitrary. Each line is
a light ID, a dash, and a comma-separated list of lights it is connected to.
Connections are undirected (`1-2` is the same as `2-1`).

```
7-8
6-9,8
1-4,6           4--9--2
5-7,6,2         |  |  |
9-2,4     =>    1--6--5
3-1             |  |  |
8-3             3--8--7
```

In the example, the light in the middle of the grid is 6.

**What is the ID of the light which is exactly in the middle of the grid?**

### Part Two

The grid now has to be placed on the plane with the right orientation: the
lights with IDs 1, 2 and 3 go at fixed coordinates (`47,30`, `29,59` and
`56,35`), and the rest of the grid is flipped and rotated to match.

In the example, placing 1 at `11,20`, 2 at `10,22` and 3 at `12,20` puts light 7
at `12,22`.

**Once the grid is correctly positioned, what are the coordinates of the light
with ID 2026?**

## My approach

### Part One

**Complexity:** O(N·√N) for N lights (an n×n grid, with N = n²).

To efficiently access and connect lights, we store them all in a contiguous
array, with the ID as the index. This gives O(1) lookup with minimal overhead,
and it is only a bit wasteful (but the number of IDs is low, so we can afford
it). As we parse the lights, we store them in our big array with their
connections (in both directions, we store a->b and b->a).

My original idea was to shave off the edges until only one light remains. To do
this, I iterate over the entire array, store the edges and corners (those that
have only 2 or 3 connections), and delete them. I do this until the border
has only 8 lights (a 3x3 block), meaning only the center remains inside.

The approach is fast and it works. We iterate over the entire array about half
as many times as the side length, so it is worse than linear.

### Part One (fast)

**Complexity:** O(N) for N lights.

After looking at Part Two, I realized my approach was not the intended one, so
back to the drawing board. I remembered BFS can be used to fill a map with
distances, so I added a `distance` (from the edge) field and implemented a BFS
that starts with the edges and that increases distance by one on every new
visit. The result is that the light with the maximum distance is the center.

As BFS and parsing are linear, this approach has lower complexity. However, both
are fast enough (~5ms) that the difference is negligible.

### Part Two

**Complexity:** O(N) for N lights.

The BFS approach shines here. The idea is to obtain coordinates for lights
1, 2, 3 and 2026 in whatever coordinate system, and then try all possible
orientations to find the one that works.

To obtain the coordinates, we measure the distance from two corners on the same
side to every light (using BFS once again! The first corner is the first light
we find with two connections, the second corner is the closest corner we find
during the first BFS), storing them in `d1` and `d2`. We want coordinates that
put our first corner at (0,0) and grow downwards and to the right. That is, the
first corner goes at the top left. The drawing below shows how to obtain
coordinates from these distances:

```
       c -->
       0 1 2 3 4
 r  0  A-----+ .      A -> P: c steps right, r steps down
 |  1  . . . | .              d1 - 1 = r + c
 v  2  . . . P .
    3  . . . | .      B -> P: c steps right, w - r steps up
    4  B-----+ .              d2 - 1 = (w - r) + c
```

Solving the system above (where w = n - 1 is the distance between both
corners), we get r and c for every light we care about (1, 2, 3 and 2026).
Now, we try all possible orientations (4 rotations × 2 flips = 8 orientations)
by applying rotations and a flip to our 4 points. For every orientation, we
calculate the translation that would take our point 1 to our target 1 (47,30).
We apply that translation to our points 2 and 3 and, if those match their
targets, we have the correct orientation! Applying the translation to 2026
gives us our result.
