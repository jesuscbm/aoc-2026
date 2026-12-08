# Day 8: Word Pass

Puzzle: <https://adventofcode.com/2026/day/8>

## The problem

### Part One

The input is a seed (a short string of letters) and two parameters: a password
start and a password length.

The seed is extended into a much longer string over a series of steps. On step
N (starting at N=1), take the N letters starting from the Nth letter of the
string, and append them in reverse order to the end of the string.

```
Seed: abcde                Step 1:  abcde       + a     -> abcdea
Password start: 60         Step 2:  abcdea      + cb    -> abcdeacb
Password length: 8         Step 3:  abcdeacb    + edc   -> abcdeacbedc
                           ...
```

Once the string is long enough, the password is the `length` letters beginning
at the `start`th letter (1-indexed). In the example, after 11 steps the string
is:

```
abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceacbedeacc
                                                           ^^^^^^^^
```

so the password is `dceacbed`.

**What is the password?**

### Part Two

Same algorithm, but `100000000000000` has to be added to the password start.
In the example, the start becomes `100000000000060`, and the password is
`edebcaac`.

**What is the new password?**

## My approach

### Part One

**Complexity:** O(P) time and memory, for password start P.

As I initially couldn't think of anything better, I just followed the
constructive algorithm from the statement. I parse the parameters, build the
full string in memory, and then read the corresponding substring.

### Part Two

**Complexity:** O(L·√P) time and O(1) memory, for password length L and
password start P.

The string up to the start point is too big to fit in memory. Keeping only
chunks could perhaps be possible, but it was clear that was not the intended
solution. Instead, as every letter in the full string references another
letter, we try to find the position of every referenced letter recursively
until we fall inside the seed.

Given a position `i`, we want to find the position `î` it references. First we
look for `n`, the step in which `i` was generated. As every step `s` generates
`s` new letters, we can add `s` iteratively until we exceed `i`.

Once we have `n`, we compute the offset of `i` (its position inside the window
generated in step `n`), and then `î` with the formula `2n - 2 - offset`. This is
because the first position referenced in a window increases by two every window
(starting with 0 for window 1), and decreases by one with every offset (because
we read backwards).

We do this process: find `n`, find `offset`, find `î`... iteratively until `î`
falls inside the seed, at which point we have our character.

We do this process once for every password character, and every process takes
around √P steps: finding `n` is the hard part, and it takes about √i steps
(the sum of the `s` grows quadratically).

### Part Two (fast)

**Complexity:** O(L·log log P) time and O(1) memory, for password length L and
password start P.

This was my initial approach, but as I was having trouble with the indices, I
decided to do it last. The idea is the same, but we find `n` using a formula
instead of a loop. We know that the first `n - 1` windows add up to `n(n-1)/2`
letters. With S as the size of the seed, `n` is the largest value that
satisfies:

```
S + n(n-1)/2 <= i
-> Quadratic formula ->
n = floor([1 + √(1 + 8 * (i - S))]/2)
```

This saves us the loop to find `n`, making the step back O(1), so the only
complexity comes from the number of steps back. As every step reduces `i` to
around its square root, it takes O(log log P) steps back to reach the seed.

I also applied this change to part one for consistency. As a caveat, applying
the formula can fail due to loss of precision in floating-point arithmetic.
That didn't happen with my input, but a safe version would add a small loop
after the formula to fine-tune `n`.
