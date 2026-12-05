# Day 5: Rhythmic Factory

Puzzle: <https://adventofcode.com/2026/day/5>

## The problem

### Part One

A fancy microwave starts by displaying `0`. Its buttons (the puzzle input) can be:

| Button   | Effect                                           |
|----------|--------------------------------------------------|
| `[A]`    | append the digits of `A` to the display          |
| `[*A]`   | multiply by `A`                                  |
| `[/A]`   | divide by `A`, rounding down                     |
| `[A->B]` | replace every digit `A` with `B`                 |
| `[oct]`  | rewrite the number in octal                      |
| `[bksp]` | remove the rightmost digit                       |

Find every distinct number that can be reached in **at most three** button
presses from `0`. With the buttons `[9] [*9] [/2] [1->9] [oct] [bksp]`, there
are 22 reachable numbers and they sum to 4268.

**What is the sum of every number reachable in at most three button presses?**

### Part Two

Now there is **no limit** on the number of presses. However, the screen shows at
most four digits: a button press that would make the number longer than four
digits does nothing instead (e.g. `[*2]` on `8192` leaves `8192`).

With the example buttons, the sum of every distinct reachable number is
`35332647`.

**What is the sum of every number reachable in any number of button presses?**

## My approach

In my implementation, I overdid the structures I use, but the idea remains. All
operations can be implemented directly over numbers, there is no need to have a
digit representation in a string. This is faster and uses less space, but a bit
less readable.

We parse and store all buttons in a vector, along with a `NOOP` button that
represents not pressing anything. Once the buttons are implemented, we do a DFS
using a recursive function `search`. The function has to keep track of the
`current` number we are working with.

### Part One

**Complexity:** O(b³), where b is the number of buttons.

Bounded DFS with `depth`, which increases by one on each call, and `goal`.
When `depth == goal`, we are deep enough and we store the current value in a
set to prevent duplicates.

On every call to `search`, we test for the base case `depth == goal`, then we
alter `current` in all possible ways (try all buttons) and call `search` on
every alteration.

Once we have explored all paths of buttons, we have a full set of visited
numbers and we can iterate.

### Part Two

**Complexity:** O(M·b), where M = 10⁴ is the number of possible values and b the number of buttons (O(M·b·log M) with the set in `two_slower.cpp`).

Now it is unbounded, so we have to avoid cycles. We stop searching when we get
to already visited numbers or numbers that are too big (as they do nothing, so
they are 1-cycles too). Instead of a set, we now use an array of bools (tells
us whether each index has been visited). This gives us constant lookup with
minimal memory. As we don't have a set, the sum has to be added by the `search`
function on every new visit, instead of collected at the end.

An approach with the bool array is in `./two.cpp` and with a set in
`./two_slower.cpp`. Using an array we go from 7.7 ms to 2.9 ms (2.6x faster).
We also use 10% less memory.
