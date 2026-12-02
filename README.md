*This project has been created as part of the 42 curriculum by clstorre, joellin.*

# push_swap

> Because Swap_push doesn't feel as natural.

## Description

**push_swap** is an algorithmic project written in C. The program receives a list of distinct integers (stack `a`) and must print on the standard output the **shortest possible sequence of operations** that sorts them in ascending order (smallest number on top), using only two stacks (`a` and `b`) and a limited instruction set:

| Operation | Effect |
|-----------|--------|
| `sa` / `sb` / `ss` | Swap the first two elements of `a` / `b` / both |
| `pa` / `pb` | Push the top of `b` onto `a` / the top of `a` onto `b` |
| `ra` / `rb` / `rr` | Rotate up (first element becomes last) on `a` / `b` / both |
| `rra` / `rrb` / `rrr` | Reverse rotate (last element becomes first) on `a` / `b` / both |

The goal of the project is to make algorithmic complexity concrete: every strategy is measured in **number of push_swap operations generated**, not in classical CPU time.

The program embeds **four strategies**, selectable at runtime:

| Flag | Strategy | Complexity (in operations) |
|------|----------|----------------------------|
| `--simple` | Min extraction (selection sort adaptation) | O(n²) |
| `--medium` | Chunk-based sorting (√n chunks) | O(n√n) |
| `--complex` | LSD radix sort on normalized indices | O(n log n) |
| `--adaptive` *(default)* | Chooses a method according to the measured disorder | O(n²) / O(n√n) / O(n log n) per regime |

Before any move, the program computes a **disorder metric** between 0 and 1: the ratio of inverted pairs (`a[i] > a[j]` with `i < j`) over the total number of pairs. 0 means already sorted, 1 means sorted in reverse.

## Instructions

### Compilation

```bash
make          # builds push_swap (and libft)
make bonus    # builds the checker
make clean    # removes object files
make fclean   # removes object files and binaries
make re       # fclean + all
```

Compiled with `cc -Wall -Wextra -Werror`. The Makefile does not relink.

### Usage

```bash
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <int1> <int2> ...
```

- The first argument is the top of stack `a`.
- Without any argument, the program prints nothing and gives the prompt back.
- On invalid input (non-integer, out of `int` range, duplicates), it prints `Error\n` on **stderr**.

### Examples

```bash
$> ./push_swap 2 1 3 6 5 8                      # default: --adaptive
$> ARG="4 67 3 87 23"; ./push_swap $ARG | wc -l  # count operations
$> ARG="4 67 3 87 23"; ./push_swap --complex $ARG | ./checker_linux $ARG
OK
$> ./push_swap --simple 3 2 3
Error
```

### Benchmark mode

`--bench` prints metrics on **stderr** after sorting (the operations stay on stdout, so piping to a checker still works):

```bash
$> ./push_swap --bench $(shuf -i 0-9999 -n 500) 2> bench.txt | ./checker_linux ...
$> ./push_swap --bench $(shuf -i 0-9999 -n 100) > /dev/null   # metrics only
```

Displayed information:
- disorder (percentage, two decimals);
- strategy name and its theoretical complexity class;
- total number of operations;
- count per operation (`sa sb ss pa pb ra rb rr rra rrb rrr`).

### Checker (bonus)

```bash
$> ./push_swap 3 2 1 0 | ./checker 3 2 1 0
OK
```

`checker` reads operations from stdin, applies them to the given stack and prints `OK` if `a` is sorted and `b` is empty, `KO` otherwise, `Error` on stderr for invalid arguments or instructions.

## Algorithms

All strategies first **normalize** the values: each number is replaced by its rank (0 to n−1). This makes the chunk ranges and the radix bits independent from the actual values (negative numbers, large gaps).

Small inputs (2, 3 and 5 elements) are handled by dedicated hard-coded routines whatever the strategy, since they are the cases where optimal sequences matter most.

### 1. Simple — min extraction, O(n²)

1. Find the position of the minimum in `a`.
2. Bring it to the top with `ra` or `rra`, whichever is shorter (≤ n/2 moves).
3. `pb` it.
4. Repeat until `a` is empty (or has 3 elements, sorted by `sort_three`), then `pa` everything back.

**Time:** each extraction costs at most n/2 rotations + 1 push, for n extractions → O(n²) operations.
**Space:** O(n) (the two stacks).

### 2. Medium — chunk sorting, O(n√n)

1. Split the ranks into about √n chunks of about √n values each.
2. Scan `a`: when the top element belongs to the current chunk, `pb` it (and `rb` it if it is in the lower half of the chunk, so that `b` stays roughly ordered); otherwise `ra`. Move to the next chunk when the current one is fully pushed.
3. Push back to `a`: repeatedly bring the maximum of `b` to the top (shortest rotation direction) and `pa`.

**Time:**
- Phase 2: each of the √n chunks needs at most one full pass over `a` (≤ n rotations) → O(n√n).
- Phase 3: since `b` is grouped by chunk, the current maximum lies inside the highest remaining chunk, close to the top or the bottom of `b`: each retrieval costs O(√n) rotations → O(n√n).

**Space:** O(n).

### 3. Complex — LSD radix sort, O(n log n)

Working on normalized ranks in binary, for each bit from least to most significant:
- for each of the n elements of `a`: `pb` if the bit is 0, `ra` if it is 1;
- then `pa` everything back.

After the last bit, `a` is sorted.

**Time:** ⌈log₂ n⌉ passes × at most 2n operations → O(n log n).
**Space:** O(n).

For 500 random numbers this gives ~6 800 operations and ~1 100 for 100 numbers (under the 12 000 / 2 000 pass thresholds).

### 4. Adaptive — disorder-based, learner's design

The disorder is computed once, before any move, then:

| Regime | Condition | Method | Bound |
|--------|-----------|--------|-------|
| Low | disorder < 0.2 | Simple (min extraction, with an early exit when `a` is already sorted or only needs a rotation) | O(n²) |
| Medium | 0.2 ≤ disorder < 0.5 | Chunk sorting | O(n√n) |
| High | disorder ≥ 0.5 | Radix sort | O(n log n) |

**Rationale for the thresholds:**
- **< 0.2:** few inversions means most elements are already in place relative to each other. A local, simple method avoids the fixed cost of the radix passes (which always do ⌈log₂ n⌉ full traversals even on almost-sorted input) and is very cheap on small or nearly-sorted stacks.
- **0.2 – 0.5:** the input is significantly shuffled but still has structure; chunks exploit it while keeping a good average operation count.
- **≥ 0.5:** the input is close to random or reversed; radix gives a guaranteed O(n log n) bound regardless of the arrangement.

Note: a uniformly random permutation has an expected disorder of 0.5, so random inputs fall on either side of the last threshold; both medium and complex strategies meet the benchmark requirements.

**Space:** O(n) in every regime (two stacks + the normalized ranks array). Computing the disorder itself costs O(n²) comparisons in CPU time but **zero operations**, so it does not affect the operation-count complexity.

> ⚠️ Adjust this section to match your actual implementation (method used in each regime, thresholds, special cases) — the evaluators will ask you to justify it.

## Performance

| Input size | Pass | Good | Excellent | Ours (average) |
|------------|------|------|-----------|----------------|
| 100 | < 2000 | < 1500 | < 700 | ~833 (max 1084) |
| 500 | < 12000 | < 8000 | < 5500 | ~6011 (max 6784) |

## Contributions

| Learner | Contributions |
|---------|---------------|
| `clstorre` | *medium, complex strategies & string argument* |
| `joellin` | *parsing & error handling, stack operations, simple strategy, disorder metric, adaptive selector, `--bench` mode, checker* |

Both learners reviewed and understand all the implemented algorithms.

## Resources

- [Big O notation — Wikipedia](https://en.wikipedia.org/wiki/Big_O_notation)
- [Radix sort — Wikipedia](https://en.wikipedia.org/wiki/Radix_sort)
- [Inversion (discrete mathematics) — Wikipedia](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)) — basis of the disorder metric
- [Sorting algorithms visualized — VisuAlgo](https://visualgo.net/en/sorting)
- Jamie Dawson, *Push_Swap: The least amount of moves with two stacks* (Medium article)
- Push_swap visualizer and community testers (e.g. `push_swap_visualizer`, `push_swap_tester` on GitHub)

### Use of AI

- **Used for:** drafting the structure of this README, explaining complexity notions (Big-O in the operation model), explanation of operations, explanation of the algorithm, and audit
