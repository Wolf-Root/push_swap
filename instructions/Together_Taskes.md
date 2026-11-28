# Together Tasks

These tasks are done by **both** of you. Do them side by side or review each other's work.

How to use this file: change `[ ]` to `[x]` when a task is done.

---

## Task 1: Shared header and rules (Day 0)
- [ ] Choose the stack structure
- [ ] Write `push_swap.h` with all function names, inputs and outputs
- [ ] Decide the one move function (run + print + count)
- [ ] Set up the Git repository, both names added as contributors
- [ ] One branch each, merge often
- [ ] Pick a time for a short daily talk (10 minutes)

---

## Task 2: Adaptive algorithm
**Goal:** pick a method based on the disorder.

| Disorder            | Method (must be this class) |
|---                  |---                          |
| below 0.2           | O(n²) method                |
| 0.2 up to below 0.5 | O(n√n) method               |
| 0.5 or more         | O(n log n) method           |

- [ ] Compute the disorder before doing any move
- [ ] Choose the method for each range (you can reuse Person A's and Person B's algorithms)
- [ ] Test each range with example inputs
- [ ] Write down **why** you chose these thresholds (needed for the README)
- [ ] Check that it is as good as or better than a single strategy

**Idea to improve:** for very low disorder, a small fix (like a few `sa` or `ra`) may beat a full sort. Test it.

---

## Task 3: Testing

### Error cases
- [ ] Letters, symbols, empty string
- [ ] Numbers above or below the int limits
- [ ] Duplicates
- [ ] No arguments

### Small cases
- [ ] 1 number
- [ ] 2 numbers (sorted and not sorted)
- [ ] 3 numbers (all 6 orders)
- [ ] 5 numbers (try many random orders)

### Big cases
- [ ] 100 random numbers, 20 runs, all `OK`, all under the limit
- [ ] 500 random numbers, 20 runs, all `OK`, all under the limit
- [ ] Negative and positive numbers mixed

### Flags
- [ ] Each flag works with 3, 5, 100, and 500 numbers
- [ ] `--bench` writes only to stderr
- [ ] Stdout has only moves

### Quality
- [ ] `norminette` on all files
- [ ] `valgrind --leak-check=full` on several inputs
- [ ] Run `make` twice (no relinking)
- [ ] `make fclean` removes everything it should

---

## Task 4: README
The first line must be in italics:

```
*This project has been created as part of the 42 curriculum by <login1>, <login2>.*
```

- [ ] **Description:** what the project is and its goal
- [ ] **Instructions:** how to compile and run, with the flags
- [ ] **Resources:** articles and tutorials you used
- [ ] **AI usage:** which tasks, which parts of the project
- [ ] **Algorithms:** each algorithm explained and justified
- [ ] **Adaptive:** thresholds, reason for them, techniques in each range
- [ ] **Complexity:** short upper-bound argument for time and space (counted in moves)
- [ ] **Contributions:** who did what
- [ ] Each person writes about their own parts, then you review each other's text

---

## Task 5: Cross-teaching (very important)
During the defense either of you can be asked about **any** part of the code, and you may be asked to change a few lines.

- [ ] A explains B's code, out loud
- [ ] B explains A's code, out loud
- [ ] Both can explain the disorder function
- [ ] Both can explain every algorithm and its complexity
- [ ] Both can explain the Makefile and the move function
- [ ] Practice a small change: for example, change a threshold, add a print, or fix a small bug live

---

## Task 6: Defense preparation
- [ ] Read the subject together one last time
- [ ] Clean repository: no extra binaries, no `.o` files
- [ ] Check file names
- [ ] Run the full test list once more on a fresh clone
- [ ] Prepare simple answers to: "How does it work?", "Why this algorithm?", "What is its complexity?", "How did you use AI?"
- [ ] Both people are present on defense day