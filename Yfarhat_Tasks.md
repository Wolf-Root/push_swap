# Yfarhat Tasks

**Your role:** Disorder function, Medium algorithm, Complex algorithm, Flag selection, Performance tuning.

While Person A builds the stack and moves, start with Task 1 (it needs no stack).

How to use this file: change `[ ]` to `[x]` when a task is done.

---

## Task 0: Shared header (with Person A)
- [ ] Agree on the stack type
- [ ] Agree on function names, inputs and outputs in `push_swap.h`
- [ ] Agree on ONE move function
- [ ] Agree on Git rules

---

## Task 1: Disorder function
**Goal:** a number from 0 to 1 that says how messy the list is.

Idea: look at every pair (i, j) with i before j. If `a[i] > a[j]`, that is a mistake.

```
disorder = mistakes / total_pairs
```

- [ ] Write the function
- [ ] Compute it **before** any move
- [ ] Handle a list of 0 or 1 numbers (no division by zero)

**Tests:**
```
2 1 3 6 5 8   -> 2 mistakes / 15 pairs = about 0.13
1 2 3 4 5     -> 0
5 4 3 2 1     -> 1
```

---

## Task 2: Rank the numbers (helper for later)
**Goal:** replace each number by its rank (0, 1, 2, ...), so negative numbers and big numbers are no problem.

Example: `-5 100 3` becomes `0 2 1`.

- [ ] Write a function that gives each number its rank
- [ ] Test with negative numbers

This makes radix and chunk algorithms much easier.

---

## Task 3: Medium algorithm, O(n√n)
**Goal:** chunk-based sorting.

Idea:
1. Split the ranks into about `√n` chunks.
2. Push numbers to b chunk by chunk (`pb`), keeping b roughly organized.
3. Bring numbers back to a in order, always taking the biggest first (use `rb` or `rrb` to get it to the top).

- [ ] Choose the chunk size (about `√n`)
- [ ] Push phase works
- [ ] Return phase works
- [ ] Sorts any list correctly
- [ ] Checker says `OK`

**Tip:** when you rotate, choose the shorter direction (`rb` or `rrb`).

---

## Task 4: Complex algorithm, O(n log n)
**Goal:** radix sort is the easiest choice.

Idea (LSD radix with ranks):
1. For each bit, from lowest to highest:
   - Go through all numbers in a. If the bit is 0, `pb`. If it is 1, `ra`.
   - Then `pa` everything back from b.
2. After all bits, a is sorted.

- [ ] Compute the number of bits needed from the biggest rank
- [ ] One pass per bit works
- [ ] Sorts any list correctly
- [ ] Checker says `OK`

Other choices if you want: merge sort or quick sort with two stacks. Radix is simpler.

---

## Task 5: Strategy selection (flags)
**Goal:** connect each flag to its algorithm.

- [ ] `--simple` runs Person A's O(n²) algorithm
- [ ] `--medium` runs your O(n√n) algorithm
- [ ] `--complex` runs your O(n log n) algorithm
- [ ] `--adaptive` runs the adaptive algorithm (also the default with no flag)
- [ ] Each flag works for **any** input size and any disorder
- [ ] Each strategy gives its name and complexity class to the `--bench` output

---

## Task 6: Performance tuning
**Goal:** reach the score targets.

| Numbers | Pass        | Good       | Excellent  |
|---      |---          |---         |---         |
| 100     | under 2000  | under 1500 | under 700  |
| 500     | under 12000 | under 8000 | under 5500 |

- [ ] Test 100 random numbers, 20 times, note the worst result
- [ ] Test 500 random numbers, 20 times, note the worst result
- [ ] Everything is under the pass limit
- [ ] Try to reach good or excellent

**Test command:**
```
ARG=$(shuf -i 0-9999 -n 100 | tr '\n' ' ')
./push_swap $ARG | wc -l
./push_swap $ARG | ./checker_linux $ARG
```

**Ways to improve:** rotate in the shorter direction, use `rr` and `rrr` when both stacks need the same rotation, choose better chunk sizes.

---

## Teach your partner
After each task, explain it out loud to Person A, then let them explain it back.

- [ ] Disorder function explained
- [ ] Ranking explained
- [ ] Medium algorithm explained
- [ ] Complex algorithm explained
- [ ] Flag selection explained

## Final checks (your files)
- [ ] `norminette` passes
- [ ] `valgrind --leak-check=full` shows no leaks
- [ ] No crashes with strange input
- [ ] No global variables