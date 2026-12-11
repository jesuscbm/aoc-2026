# Day 11: Sprawling Warehouse

Puzzle: <https://adventofcode.com/2026/day/11>

## The problem

### Part One

The input is a program for a machine with a single register, the accumulator
(`acc`). There are only two instructions:

- `acc = acc + X`: adds `X` to the accumulator.
- `acc = X - acc`: stores `X` minus the accumulator into the accumulator.

Any instruction may be followed by one condition, and then only runs if it
holds:

- `... if acc < Y`: runs only if the accumulator is less than `Y`.
- `... if acc > Y`: runs only if the accumulator is greater than `Y`.

The accumulator starts with the item number, the instructions run once from
top to bottom, and the final value is the location ID of that item.

```
acc = acc + 48 if acc < 460
acc = 1538 - acc
acc = 2109 - acc if acc > 1055
acc = acc + 513
acc = acc + -8 if acc > 1554
acc = 3937 - acc
acc = 4773 - acc if acc > 2385
acc = acc + 1 if acc > 2380
acc = 4765 - acc if acc < 2382
acc = acc + -1 if acc < 2384
acc = 4769 - acc if acc < 2385
acc = acc + -359
```

Running this program on item number `2026` gives location ID `3545`.

**What location ID does the logistics software report for item number 2026?**

### Part Two

It turns out the program runs the other way: it takes a location ID and
returns the item number stored there. Location IDs can be any integer,
including negative ones. We need every location ID that produces item number
`2026`.

In the example there are exactly `40` such location IDs:

```
412, 415, 416, 421, 422, 423, 424, 429, 430, 433, 438, 441, 442, 447,
448, 449, 450, 455, 456, 459, 460, 463, 464, 469, 470, 471, 472, 477,
478, 481, 486, 489, 490, 495, 496, 497, 498, 503, 504, 507
```

**How many location IDs produce item number 2026?**

## My approach

### Part One

**Complexity:** O(N) for N instructions.

This first part is very straightforward. We parse the instructions and
evaluate them one by one, starting with `acc = 2026`.

### Part Two

**Complexity:** O(N x 2^C) for N instructions, C of which are conditionals.

For part two, I initially did a BFS backwards. Starting with 2026, I applied
the inverse of each instruction, from the end to the beginning. When the
instruction was conditional, and there were two possible inverses, I pushed
both into the BFS queue. This approach works, but it is exponential in
complexity. With more than 80 conditionals in the input, it is not feasible.

The approach that got me there was thinking forward. Instead of applying the
transformations to a single number, I apply them to ranges of numbers. If the
transformation has a conditional, I split a range into two and only apply it
to the matching range. Equal ranges (not overlapping, equal) get merged and
count with higher multiplicity. In the end, I have a list of ranges, and those
that contain 2026 (with multiplicity) are the number of preimages.

We can see that in the worst case, when we never get to merge any ranges, this
explodes like our BFS (if every condition doubles the numbers the ranges).
However, conditions will usually not double all ranges, but just add one or two
more, and our merging is efficient enough that runtime falls under 10ms.
