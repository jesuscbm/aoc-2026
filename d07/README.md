# Day 7: Lava Flows

Puzzle: <https://adventofcode.com/2026/day/7>

## The problem

### Part One

The input is a list of 2D locations, each named by a unique sequence of capital
letters. Each location is described in one of three ways:

- `X is at 123,456`: X is at absolute coordinates `123,456`.
- `Y is -2,+8 from X`: Y is X plus the offset `-2,+8`.
- `Z is between X and Y`: Z is exactly halfway between X and Y.

Instructions can reference locations defined later in the file, and many of
them are unrelated to the one we care about.

```
A is at 10606,13707
B is +17,-161 from A             B = A + (17,-161)       = 10623,13546
C is -91,+60 from D              D = mid(E, B)           = 10501,13717
E is at 10379,13888       =>     C = D + (-91,+60)       = 10410,13777
G is +0,-0 from H                SHOVEL = mid(F, C)      = 10185,13797
SHOVEL is between F and C
F is at 9960,13817
D is between E and B
```

In the example, the SHOVEL is at `10185,13797`.

**What are the coordinates of the SHOVEL?**

### Part Two

Using the same location instructions, we now need to find a different location:
the one named `X`.

**What are the coordinates of the X?**

## My approach

### Part One

**Complexity:** O(N) for N labels.

For the first part, I parsed all lines into `Position` objects, which contain
the information we learn. I assumed every tag had just one condition, and that
following those conditions would get the result (if A depends on B, try to
find B; if B depends on C, try to find C...). Tags are also converted into
`uint64_t` for better hashing and to avoid dealing with strings.

Doing DFS, it worked for the initial condition "SHOVEL".

### Part Two

**Complexity:** O(N³) for N labels.

For this part, the problem is that X cannot be resolved with a forward search.
There is no line of the type `X is _ from B`. Instead, X is only mentioned in
a line of the type `B is _ from X`. The dependencies we need to solve for X
are also of this kind.

Originally I started trying to improve upon the solution to Part One. After
realizing it couldn't work, I tried a backwards BFS: starting from the tags
whose position I know, iterating over the relative positions that mention this
known tag to learn those too. However, this approach doesn't work because
the input appears to contain arbitrarily complicated cycles. The state machine
was getting too complex and the code was almost unreadable.

Finally, I changed the approach. As is usual in AoC problems, this is
just a system of equations. Every line can be understood as an equation:

- `X is at 123,456` -> `X = (123,456)`
- `Y is -2,+8 from X` -> `Y - X = (-2,8)`
- `Z is between X and Y` -> `2Z - X - Y = (0,0)`

We can then use Eigen (a linear algebra C++ library) to solve this system. We
build an L x N (L = number of lines) sparse matrix with our coefficients, and
an L x 2 matrix with the scalar results. Now we can use Eigen's QR solver to
solve the system Ax=b. Finally, once we have x, we care about the value of x
that matches X's column.

As solving these systems is ~O(N³), that is our complexity. 

### Part Two (Fast)

**Complexity:** O(N³) for N labels.

The idea is the same, but after a while I decided using Eigen was cheating, so
I implemented my own Gaussian elimination over fixed-size arrays. This is
asymptotically worse than Eigen's sparse QR, but for this small size it is much
faster. The average runtime decreases from 146ms to 20ms (7.3x faster).
