# Yaboualk Tasks

**Your role:** Foundation (parsing, stack, moves), Simple algorithm, Bench mode, Makefile, Checker (bonus).

Other people depend on your first tasks, so do **Tasks 1 to 4 first**.

How to use this file: change `[ ]` to `[x]` when a task is done.

---

## Task 0: Shared header (with Person B)
- [ ] Agree on the stack type (for example a linked list of `int`)
- [ ] Agree on function names, inputs and outputs in `push_swap.h`
- [ ] Agree on ONE move function, for example `do_op(stacks, "sa")`
- [ ] Agree on Git rules (one branch each, merge often)

---

## Task 1: Parse the arguments
**Goal:** read numbers and flags from `argv`.

- [ ] Read the flags: `--simple`, `--medium`, `--complex`, `--adaptive`, `--bench`
- [ ] Flags can appear before the numbers
- [ ] The first number is the **top** of stack a
- [ ] Convert text to int yourself (write your own `ft_atoi` that checks overflow)

**Test:** `./push_swap --simple 3 2 1` loads 3 numbers and detects the flag.

---

## Task 2: Error handling
**Goal:** print `Error\n` on **stderr** for bad input.

- [ ] Not a number (`one`, `1a`, `+`, `-`)
- [ ] Number outside the int range (above 2147483647 or below -2147483648)
- [ ] Duplicates
- [ ] No arguments: print nothing and return
- [ ] Free all memory before exiting on error

**Tests:**
```
./push_swap 0 one 2 3      -> Error
./push_swap 3 2 3          -> Error
./push_swap 2147483648     -> Error
./push_swap                -> (nothing)
```

---

## Task 3: Stack and the 11 moves
**Goal:** build the stacks and all the operations.

- [ ] Stack structure (a and b)
- [ ] `sa`, `sb`, `ss`
- [ ] `pa`, `pb`
- [ ] `ra`, `rb`, `rr`
- [ ] `rra`, `rrb`, `rrr`
- [ ] Each move does nothing if the stack is too small (see the subject)

**Test by hand:** use the example from the subject (`2 1 3 6 5 8`) and check each step.

---

## Task 4: The move function (counts and prints)
**Goal:** one place where every move is run, printed, and counted.

- [ ] Run the move on the stacks
- [ ] Print the move name followed by `\n` on stdout
- [ ] Keep a counter for each of the 11 move types
- [ ] Keep a total counter

**Rule:** nobody prints a move any other way. This makes `--bench` easy.

---

## Task 5: Makefile
- [ ] Rules: `NAME`, `all`, `clean`, `fclean`, `re`, `bonus`
- [ ] Flags: `-Wall -Wextra -Werror`, compiler `cc`
- [ ] Does **not relink** (run `make` twice, the second time should do nothing)
- [ ] If you use libft, compile it from the Makefile

---

## Task 6: Simple algorithm, O(n²)
**Goal:** a basic sort that is easy to understand.

Pick one idea:
- **Selection style:** find the smallest number, rotate it to the top, `pb`. Repeat. Then `pa` everything back.
- **Insertion style:** push numbers to b, then insert them back in the right place.

- [ ] Handle 2 numbers
- [ ] Handle 3 numbers (at most 2 or 3 moves)
- [ ] Handle 5 numbers
- [ ] Handle any size
- [ ] Already sorted list prints nothing
- [ ] Verified with the checker: `OK`

**Tip:** write the small cases (2, 3, 5) first. Bigger algorithms often reuse them.

---

## Task 7: `--bench` mode
**Goal:** print statistics to **stderr**, only when `--bench` is given.

- [ ] Disorder as a percent with 2 decimals (example: `49.93%`)
- [ ] Strategy name and its complexity class
- [ ] Total number of moves
- [ ] Count of each move type (`sa sb ss pa pb ra rb rr rra rrb rrr`)
- [ ] Every line starts with `[bench]`
- [ ] Operations still go to stdout

**Test:** `./push_swap --bench 2 1 3 6 5 8 2> bench.txt | ./checker_linux 2 1 3 6 5 8`

---

## Task 8 (Bonus): `checker` program
**Only start this when the mandatory part is perfect.**

- [ ] Take stack a from the arguments
- [ ] Read moves from stdin (one per line)
- [ ] Run them on the stack
- [ ] Print `OK` if a is sorted and b is empty, otherwise `KO`
- [ ] Print `Error` on stderr for bad numbers, duplicates, unknown or badly formatted moves
- [ ] No arguments: print nothing
- [ ] `bonus` rule in the Makefile, files named `*_bonus.c` and `*_bonus.h`

---

## Teach your partner
After each task, explain it out loud to Person B, then let them explain it back.

- [ ] Parsing and errors explained
- [ ] Stack and moves explained
- [ ] Simple algorithm explained
- [ ] Bench mode explained
- [ ] Checker explained (if done)

## Final checks (your files)
- [ ] `norminette` passes
- [ ] `valgrind --leak-check=full` shows no leaks
- [ ] No crashes with strange input
- [ ] No global variables