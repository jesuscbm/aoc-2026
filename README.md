# Advent of Code 2026

```
         .     *          .        *
     *         |      .          .
          .  --*--         *
               |   .            .     *
    .        _/#\_      *
            /#####\            .
     *     /#######\  .   ~ 2026 ~
          /####o####\      .
     .   /#o#########\        *
        /######o######\    .
       /#####o#####o###\
      /o################\      *
               |||
     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
```

This repository contains my solutions to the [Advent of Code
2026](https://adventofcode.com/2026) puzzles. One puzzle a day, all of them
solved in C++.

## File structure

Day XX's puzzle is solved in the `./dXX` folder. Every folder contains a
README with the puzzle statement and a short write-up of my solution. Each
part is solved in its own file: `one.cpp` for part one and `two.cpp` for part
two. The repo does not contain the inputs since AoC asks people not to share
them. Grab your own from the puzzle page.

On some days (e.g. day 5) I add extra files, such as a slower and a faster
implementation, so that I can compare them later with `perf`.

## Running a solution

`make` builds every part into a binary next to its source (`d05/two.cpp` →
`d05/two`). Each program takes the input file as its first argument:

```sh
make            # build
./d05/two d05/input
make clean      # remove the binaries
```

A benchmarking script can be run to test the solutions. `make bench` does the
full process.

## AI usage

No AI is used to solve the puzzles, not even for consulting. Once a puzzle is
solved to the best of my abilities, I do use AI to point out mistakes or better
practices I can use in future solutions.

AI also helps me port the puzzle statements to the READMEs, and it built the
benchmarking script.

## TODO

- [ ] Faster approach for day 7 (prune before anything).
