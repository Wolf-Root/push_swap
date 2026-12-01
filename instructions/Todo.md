# Push_swap: Master Todo

Use this file to track the whole project. Details are in:
`Yaboualk_Tasks.md`, `Yfarhat_Tasks.md`, `Together_Tasks.md`.

**Legend:** `[ ]` not done, `[x]` done. **A** = **Yaboualk**, **B** = **Yfarhat**, **A+B** = together.

Dates are not fixed. Adjust the days to your schedule.

---

## Progress overview

| Area                            | Owner 	    | Status|
|---                              |---    	    |---	|
| Shared header                   | A+B   	    | [ X ] |
| Parsing and errors              | A     	    | [ X ] |
| Stack and 11 moves              | A     	    | [ ] 	|
| Move function (print and count) | A     	    | [ ] 	|
| Makefile                        | A     	    | [ ]   |
| Disorder function               | B     	    | [ ] 	|
| Ranking helper                  | B     	    | [ ] 	|
| Simple O(n²)                    | A     	    | [ ] 	|
| Medium O(n√n)                   | B     	    | [ ] 	|
| Complex O(n log n)              | B     	    | [ ] 	|
| Flags / strategy selection      | B     	    | [ ] 	|
| Adaptive                        | A+B   	    | [ ] 	|
| `--bench` mode                  | A     	    | [ ] 	|
| Performance targets             | B (A helps) | [ ] 	|
| Testing                         | A+B		    | [ ] 	|
| README                          | A+B		    | [ ] 	|
| Cross-teaching                  | A+B		    | [ ] 	|
| Bonus: checker                  | A 		    | [ ] 	|
| Defense prep                    | A+B 		| [ ] 	|

---

## Day 0: Setup (together)
- [ ] **A+B:** Read the full subject together
- [ ] **A+B:** Create the Git repository, add both contributors
- [ ] **A+B:** Choose the stack structure
- [ ] **A+B:** Write `push_swap.h` (function names, inputs, outputs)
- [ ] **A+B:** Decide the single move function
- [ ] **A+B:** Agree on Git rules and a daily 10-minute talk
- [ ] **A+B:** Download the provided `checker_linux` and test it once

---

## Day 1: Foundations
- [ X ] **A:** Argument parsing and flags
- [ ] **A:** Error handling
- [ ] **B:** Disorder function and its tests
- [ ] **B:** Ranking helper (numbers to ranks)
- [ ] **A+B:** End of day: A explains parsing, B explains disorder

## Day 2: Stack and moves
- [ ] **A:** Stack structure
- [ ] **A:** All 11 moves
- [ ] **A:** Move function (run, print, count)
- [ ] **A:** Makefile (no relink, correct flags)
- [ ] **B:** Plan the medium and complex algorithms on paper
- [ ] **A+B:** Merge. B can now test with real moves.

## Day 3: First algorithms
- [ ] **A:** Simple algorithm (2, 3, 5 numbers first, then any size)
- [ ] **B:** Complex algorithm (radix)
- [ ] **A+B:** End of day: teach each other both algorithms

## Day 4: More algorithms
- [ ] **B:** Medium algorithm (chunks)
- [ ] **B:** Connect the flags `--simple`, `--medium`, `--complex`
- [ ] **A:** `--bench` mode
- [ ] **A+B:** Test all strategies with 100 and 500 numbers

## Day 5: Adaptive and merge
- [ ] **A+B:** Adaptive algorithm with thresholds 0.2 and 0.5
- [ ] **A+B:** `--adaptive` is the default
- [ ] **A+B:** Write down the reason for the thresholds
- [ ] **A+B:** Merge all branches, run a full test

## Day 6: Performance and quality
- [ ] **B:** Tune for 100 numbers (under 2000 to pass, aim for under 1500 or 700)
- [ ] **B:** Tune for 500 numbers (under 12000 to pass, aim for under 8000 or 5500)
- [ ] **A:** Run `norminette` on all files, fix problems
- [ ] **A:** Run `valgrind`, fix leaks
- [ ] **A+B:** Test errors, small cases, big cases (see `Together_Tasks.md`)

## Day 7: README and teaching
- [ ] **A+B:** Write the README (see required sections in `Together_Tasks.md`)
- [ ] **A+B:** Document contributions and AI usage honestly
- [ ] **A+B:** Cross-teaching session: A explains B's code, B explains A's code
- [ ] **A+B:** Practice a live small change

## Day 8: Final check
- [ ] **A+B:** Fresh clone of the repository, `make`, run all tests
- [ ] **A+B:** No extra files (`.o`, binaries)
- [ ] **A+B:** All benchmarks pass (this is needed before the bonus counts)
- [ ] **A+B:** Defense preparation questions (see `Together_Tasks.md`)

## Day 9 (optional): Bonus
**Only if the mandatory part is perfect.**
- [ ] **A:** `checker` program
- [ ] **A:** `bonus` rule in the Makefile, files named `*_bonus.c` and `*_bonus.h`
- [ ] **A:** Norm and leak check for the bonus files
- [ ] **A+B:** B explains the checker, A explains it back

---

## Final submission checklist
- [ ] Mandatory part works for all inputs and flags
- [ ] Errors go to stderr, moves go to stdout
- [ ] No global variables
- [ ] Makefile has `NAME`, `all`, `clean`, `fclean`, `re` and does not relink
- [ ] Compiles with `cc -Wall -Wextra -Werror`
- [ ] Norm passes on every file (bonus files too)
- [ ] No memory leaks, no crashes
- [ ] 100 numbers under 2000 moves, 500 numbers under 12000 moves
- [ ] README complete (first line in italics, all sections)
- [ ] Both people listed as contributors
- [ ] Both people can explain all the code

---

## Daily log (fill in as you go)

| Day   | What we finished  | Problems  | Next step |
|---    |---                |---        |---        |
| 0     |                   |           |           |
| 1     |                   |           |           |
| 2     |                   |           |           |
| 3     |                   |           |           |
| 4     |                   |           |           |
| 5     |                   |           |           |
| 6     |                   |           |           |
| 7     |                   |           |           |
| 8     |                   |           |           |