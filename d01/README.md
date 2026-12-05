# Day 1: Dusty Shed

Puzzle: <https://adventofcode.com/2026/day/1>

## The problem

### Part One

The input is a list of container IDs, one per line. Find the three IDs that
appear most often and multiply them together.

In the example, the three most common IDs are 76, 57 and 43, giving
`76 * 57 * 43 = 186276`.

**What do you get if you multiply together the three IDs which appear most often?**

### Part Two

Same list, but now find the three **least** common IDs and multiply them. In
the example they are 45, 78 and 55, giving `193050`.

**What do you get if you multiply together the three IDs which appear least
often?**

## My approach

**Complexity:** O(n + k log k), where n is the number of IDs and k the number of distinct IDs.

### Part One

The first step is to get the appearance count of every ID. To do this, as we
parse the file, we insert every new ID into a hash map (`unordered_map`) and increase
the count of IDs we have already seen. Iterating this map gives us pairs (ID, appearance_count).

We know a Max-Heap (`priority_queue` in C++) will keep the maximum element on
top. To get the n maximum elements, we just pop n times. So we build a
Max-Heap and fill it with the appearance counts. Since we need to know which ID
corresponds to which appearance count, our heap contains pairs
(appearance_count, ID), which are sorted lexicographically in C++ (by
appearance_count, with the ID breaking ties).

### Part Two

Turning the Max-Heap into a Min-Heap solves the issue. To do this, we just have
to define our `priority_queue` with the `std::greater` order (the default is
`std::less`). This inverts the order and keeps the minimum at the top of the heap.
