# Day 2: Fulminating Farmland

Puzzle: <https://adventofcode.com/2026/day/2>

## The problem

### Part One

Waypoints are laid out in a line, repeating the six-colour pattern `roygbv`
(red, orange, yellow, green, blue, violet). A robot starts on a red waypoint.

The program is a string of colour letters. For each letter, the robot moves
forward to the next waypoint of that colour (which can be a full lap of 6 if
it is already on that colour), and the total distance travelled is counted.

| Program  | Distance |
|----------|---------:|
| `obbvb`  | 16       |
| `roygbv` | 11       |
| `vbgyor` | 30       |
| `vvvvvv` | 35       |

**Starting at a red waypoint, what distance would the program cause the robot
to travel?**

### Part Two

The program is too short, and the Elves can't type new letters, so they can
only **rearrange** the existing ones. The trick: before every move, pick the
remaining instruction that makes the robot travel the furthest (e.g. on an
orange waypoint, `o` is best with distance 6, then `r` with 5, and so on).

For example, starting on red, `rybryb` becomes `rrbbyy` for a total distance
of 32.

| Program              | Rearranged | Distance |
|----------------------|------------|---------:|
| `rybryb`             | `rrbbyy`   | 32       |
| `vrvbvg`             | `rvvvbg`   | 33       |
| `groovyyoyo`         |            | 55       |
| `roygbvroygbvroygbv` |            | 103      |

**Starting at a red waypoint, what distance would the rearranged program cause
the robot to travel?**

## My approach

**Complexity:** O(n), where n is the length of the program.

### Part One

For every pair (current letter, next letter) we have to add a determined
distance. So for every pair of letters we precompute this distance and store it
in our distance matrix. This matrix is a sparse 255x255 one (there are only 6x6 pairs
of letters), but memory is cheap and this saves us parsing, which is the most
boring part.

Now we just have to iterate over each character, starting on 'r' and adding the
precomputed distance to our count.

### Part Two

A greedy strategy works here: Due to the triangular inequality, the longest
waypoint sequence is the one that travels the longest on each step. For a given
letter, the best next one is the same letter (+6), then the one before it (+5), and so on.

So in the end, as we start on red, the best order will look like:

`rr...rrvv..vvbb..bbgg..ggyy..yyoo..oo`

With as many of each character as the original sequence. To build this, we just
count the number of occurrences of each letter in the original sequence, and
then print each character that many times in this order (`rvbgyo`).
