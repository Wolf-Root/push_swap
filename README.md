*This project has been created as part of the 42 curriculum by yaboualk, yfarhat.*

# Push_swap

> Because Swap_push doesn't feel as natural

## Description

**Push_swap** is an algorithm project from the 42 curriculum.
The goal is to sort a list of integers using two stacks, **a** and **b**, and a limited set of operations, while using the **smallest possible number of operations**.

At the start, stack **a** contains the numbers (no duplicates) and stack **b** is empty.
The program `push_swap` does not print the sorted numbers.
It prints the list of operations that sorts stack **a** in ascending order, with the smallest number on top. One operation is printed per line.

### The operations

| Operation | Effect |
|---|---|
| `sa`, `sb`, `ss` | Swap the first two elements of a, b, or both |
| `pa`, `pb` | Push the top element from b to a, or from a to b |
| `ra`, `rb`, `rr` | Rotate a, b, or both (the top element goes to the bottom) |
| `rra`, `rrb`, `rrr` | Reverse rotate a, b, or both (the bottom element goes to the top) |

### Overview

The real goal of the project is to understand **algorithmic complexity** in a concrete way.
Sorting numbers is easy, but sorting them quickly with only two stacks and these moves is much harder.
The complexity of an algorithm is measured by the **number of operations it prints**, not by the number of comparisons it makes.

The program contains four strategies:

| Strategy | Flag | Complexity (in operations) | Algorithm |
|---|---|---|---|
| Simple | `--simple` | O(n²) | Selection sort adaptation |
| Medium | `--medium` | O(n√n) | Chunk-based sort |
| Complex | `--complex` | O(n log n) | Radix sort adaptation (LSD) |
| Adaptive | `--adaptive` (default) | depends on the input | Measures the disorder, then runs one of the three above |

## Features

- Four sorting strategies, selectable at runtime with a flag.
- A **disorder metric** (from 0 to 1) computed before any move.
- A **benchmark mode** (`--bench`) that prints statistics on `stderr`.
- Strict error handling (non-integers, overflow, duplicates, bad flags).
- Numbers can be given as separate arguments or inside one quoted argument.
- No memory leaks, no global variables, written according to the Norm.

## Instructions

### Requirements

- `cc` (any C compiler) and `make`
- Linux or macOS

### Compilation

```bash
make          # builds ./push_swap
make clean    # removes the object files
make fclean   # removes the object files and ./push_swap
make re       # fclean + make
```

The Makefile compiles with `-Wall -Wextra -Werror` and does not relink when nnothing has changed.

### Usage

```bash
./push_swap [strategy] [--bench] <numbers>
```

The first number is the **top** of stack a. Numbers can be separate arguments or one quoted list:

```bash
./push_swap 2 1 3 6 5 8
./push_swap "4 2 1 5"
./push_swap --simple 5 4 3 2 1
./push_swap --complex "4 67 3 87 23"
```

| Flag | Meaning |
|---|---|
| `--simple` | Force the O(n²) algorithm |
| `--medium` | Force the O(n√n) algorithm |
| `--complex` | Force the O(n log n) algorithm |
| `--adaptive` | Choose the algorithm from the disorder (default) |
| `--bench` | Print statistics on `stderr` after sorting |

Rules for the arguments:

- A flag must be its **own argument**. `"--simple 3 2 1"` (a flag inside a quoted list) is an error.
- Only **one strategy flag** is allowed, and `--bench` can appear only once.
  Using two strategy flags is an error.
- Flags can appear before, between, or after the numbers.
- If the list is empty, has one number, or is already sorted, nothing is printed.
- With no argument at all, nothing is printed.

### Errors

On any error the program prints `Error` followed by a newline on the **standard error** and exits with status 1.

Errors include:

- an argument that is not an integer (`abc`, `12abc`, `1.5`, an empty string)
- an integer outside the range of `int`
- a duplicate value
- an unknown flag, or too many strategy flags

```bash
$ ./push_swap 0 one 2 3
Error
$ ./push_swap 3 2 3
Error
```

### Benchmark mode

With `--bench`, the operations stay on `stdout` and the statistics go to `stderr`, so you can still pipe the operations to a checker:

```bash
$ ARG="4 67 3 87 23"; ./push_swap --bench --adaptive $ARG 2> bench.txt | ./checker $ARG
OK
$ cat bench.txt
[bench] disorder: 40.00%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 17
[bench] sa:  0  sb:  0  ss:  0  pa:  5  pb:  5
[bench] ra:  2  rb:  3  rr:  0  rra:  0  rrb:  2  rrr:  0
```

(This is the format of the output. The exact numbers depend on the input.)
The strategy line shows the name that was **requested** and the complexity of the algorithm that was **really used**.
With `--adaptive`, that is the one the disorder metric selected.

### Measuring the number of operations

```bash
ARG=$(shuf -i 0-9999 -n 100 | tr '\n' ' ')
./push_swap $ARG | wc -l                       # number of operations
./push_swap $ARG | ./checker $ARG        # OK or KO
valgrind --leak-check=full ./push_swap $ARG > /dev/null
```

## Algorithms

All the complexities below are counted in **number of Push_swap operations**, as required by the subject, and not in comparisons.

### Disorder metric

The disorder is a number between 0 (sorted) and 1 (reverse sorted). It is the fraction of pairs that are in the wrong order:

```
disorder = (number of pairs i < j with a[i] > a[j]) / (total number of pairs)
```

Example: `2 1 3 6 5 8` has 15 pairs and 2 mistakes (2 before 1, and 6 before 5), so the disorder is 2/15 ≈ 0.13 (13.33%). It is measured **before** any move.
It takes O(n²) comparisons, but these are computations, not operations, so they do not count in the Push_swap model.

### Ranking

Before sorting, each node receives a **rank**: its position in the sorted list (0 for the smallest, n-1 for the largest).
It is computed by counting how many values are smaller. The order is preserved, so sorting the ranks sorts the values.
Ranks remove the problems of negative numbers and big values, and they make the Medium and Complex algorithms much simpler.

### Simple: selection sort adaptation, O(n²)

**How it works**

1. While stack a has more than 3 numbers:
   - find the position of the smallest number in a,
   - bring it to the top with `ra` or `rra` (whichever is shorter),
   - push it to b with `pb`.
2. Sort the last 3 numbers of a with a special case (at most 2 operations).
3. Push everything back with `pa`. Numbers were pushed from the smallest to
   the largest, so the largest is on top of b and the smallest comes back last,
   which gives ascending order in a.

Small inputs are handled first: sorted or fewer than 2 numbers prints nothing,
two numbers need one `sa`, and three numbers use the special case directly.

**Complexity.** With k numbers in a, bringing the minimum to the top costs at
most ⌊k/2⌋ rotations, because we choose the shorter direction. Summing over
the rounds gives at most n²/4 rotations. Add n pushes to b and n pushes back to
a, so the total is at most about **n²/4 + 2n operations**, which is **O(n²)**.
Space: O(1) extra memory (the nodes themselves are only moved between stacks).

**Why this one.** We compared it with insertion sort and bubble sort.
Bubble sort needs a full rotation of the stack for every pass, so it costs many more operations on random input.
Selection sort is the easiest to explain, its worst case is easy to prove, and it is cheap on random input.
It also needs few rotations when the list is already almost sorted.

### Medium: chunk-based sort, O(n√n)

**How it works**

1. Use the ranks to split the numbers into about √n chunks, each holding about
   √n consecutive ranks (chunk 0 holds the smallest ranks, and so on).
2. **Push phase.** For each chunk, in order: bring every number of that chunk to
   the top of a (with `ra` or `rra`, whichever is shorter) and push it to b.
   After this phase, b is organized by chunk: older chunks are deeper, and the
   last chunk is on top.
3. **Return phase.** While b is not empty: find the largest number in b, bring
   it to the top with `rb` or `rrb` (shorter direction), and `pa` it to a.
   Numbers come back from the largest to the smallest, so a ends up sorted.

**Complexity.** There are about √n chunks. Each chunk needs at most one pass over a, which costs O(n) rotations, so the push phase costs O(n√n).
In the return phase, the largest number of b is always inside the last chunk(s), within
about √n positions of the top, so each return costs O(√n) rotations, which is O(n√n) in total. The total is **O(n√n)**.
Space: O(1) extra memory.

**Why this one.** It is the classic algorithm for this class. It is simple to write once ranks exist, and the chunk size gives one clear parameter to tune.

### Complex: radix sort adaptation (LSD), O(n log n)

**How it works.** It works on the **ranks**, which are the numbers 0 to n-1, so no sign has to be handled. Let B be the number of bits needed to write n-1.

For each bit, from the least significant to the most significant:

1. Look at each of the n numbers at the top of a, one by one:
   - if the bit is 0, push it to b (`pb`),
   - if the bit is 1, rotate it to the bottom of a (`ra`).
2. Push everything from b back to a (`pa`).

The pass is **stable**: pushing to b reverses the order of the zeros, and pushing back reverses it again.
After the pass for the last bit, a is sorted.

**Complexity.** Each pass costs n operations (`pb` or `ra`) plus one `pa` for each pushed number, so at most 2n operations per bit.
With B = ⌈log₂ n⌉ bits, the worst case is 2n⌈log₂ n⌉ operations, which is **O(n log n)**.
On average about half of the numbers have a 0 bit, so the cost is close to 1.5·n·B (about 1,050 operations for 100 numbers and 6,750 for 500 numbers).
Space: O(1) extra memory.

**Why this one.** It is the simplest O(n log n) algorithm to build with two stacks and a limited set of moves.
Its number of operations is almost independent of the input order, which makes it predictable.
Merge sort and quick sort need more complicated stack handling.

### Adaptive

The adaptive strategy does **not** implement a new sorting method.
It measures the disorder and then calls one of the three algorithms above:

| Disorder | Algorithm used | Complexity |
|---|---|---|
| below 0.2 | Simple (selection sort) | O(n²) |
| from 0.2 to below 0.5 | Medium (chunk-based) | O(n√n) |
| 0.5 or more | Complex (radix sort) | O(n log n) |

**Rationale for the thresholds.** The values 0.2 and 0.5 and the target complexity of each range come from the subject,
so each range is mapped to the algorithm of the matching class.
The mapping also makes sense in practice:

- A list with low disorder is almost sorted, so most numbers are already close to their place.
  Selection sort needs few rotations in that case, and it is cheap even though its worst case is O(n²).
- A random list has a disorder close to 0.5 (about half of the pairs are in the wrong order), so random input is handled by radix sort,
  the algorithm whosem cost depends least on the input order.
- The middle range uses the chunk-based algorithm as a compromise.

**Complexity of the adaptive strategy.** The disorder is computed once at the start (O(n²) comparisons, not counted in the model).
After that, the number of operations is bounded by the bound of the chosen algorithm:
O(n²) below 0.2, O(n√n) from 0.2 to 0.5, and O(n log n) from 0.5.
Space: O(n) for the two stacks (the n nodes are only moved between them) and O(1) of extra memory.

## Performance

Targets from the subject, measured with the provided checker:

| Numbers | Pass | Good | Excellent |
|---|---|---|---|
| 100 | under 2000 operations | under 1500 | under 700 |
| 500 | under 12000 operations | under 8000 | under 5500 |

Our measured results (average over 20 random lists, default adaptive mode):

| Numbers | Average operations | Worst of the runs |
|---|---|---|
| 100 | 1020 | 1084 |
| 500 | 6784 | 7033 |

## Technical choices

- **Linked lists.** Each stack is a singly linked list with a `size` field.
  The `rank` of a number is stored in its node, so it moves with the node.
- **Local stacks.** The two stack structures are local variables in `main`;
  only the nodes are allocated with `malloc`, and they are all freed before
  the program ends.
- **Parsing.** Every non-flag argument is split on spaces, and each piece is
  converted with our own integer parser, which checks the sign, the digits and
  the range of `int`. Duplicates are rejected while the numbers are added.
- **Strategy and bench.** The strategy is an Linked lists. The adaptive mode records
  which algorithm it really used, so `--bench` can print its complexity class.
- **Output.** The operations are printed with `ft_printf`. `Error` and the
  benchmark output go to `stderr`.
- **Early exits.** Nothing is printed for an input that is already sorted.
  Stacks of two and three, five numbers use special cases.

## Project structure

```
├── algorithms/      simple, medium, complex and adaptive strategies.
├── bonus/           checker program (bonus)
├── includes/        headers.
├── main.c           push_swap program source code.
├── Makefile         to Compile the program.
├── operations/      the 11 operations.
├── README.md        
├── utils/           parsing, stack helpers, ranking, disorder, bench, ft_printf, libft.
```

## Testing

- Error cases: letters, symbols, empty strings, overflow, duplicates, bad flags.
- Small lists: 1, 2, 3 and 5 numbers, in every order.
- Big lists: 100 and 500 random numbers, checked with the provided checker.
- Quoted lists: `"4 2 1 5"`, extra spaces, and mixed arguments.
- `valgrind --leak-check=full` on valid and invalid inputs.
- `norminette` on every file.

## Contributions

This is a group project of exactly two learners. Both of us understand and can
explain all the code.

| Learner | Contributions |
|---|---|
| yaboualk | parsing and error handling, the stack and the 11 operations, the Makefile, the Simple algorithm, bench mode |
| yfarhat | the disorder metric, the ranking, the Medium and Complex algorithms, strategy selection |
| Both | Adaptive strategy, testing, README, and reviewing each other's code |

## Resources

### References

- [Analysis of algorithms (Wikipedia)](https://en.wikipedia.org/wiki/Analysis_of_algorithms): Big O, Big Omega, Big Theta, and how to count the cost of an algorithm.
- [Big O notation (Wikipedia)](https://en.wikipedia.org/wiki/Big_O_notation)
- [Stack, abstract data type (Wikipedia)](https://en.wikipedia.org/wiki/Stack_(abstract_data_type)): LIFO, push, pop, and implementations with arrays and linked lists.
- [Sorting algorithm (Wikipedia)](https://en.wikipedia.org/wiki/Sorting_algorithm): overview and comparison of the classic algorithms.
- [Selection sort (AlgoMaster)](https://algomaster.io/learn/dsa/selection-sort)
- [Radix sort (AlgoMaster)](https://algomaster.io/learn/dsa/radix-sort)

### How AI was used

We used an AI assistant as a learning and review tool, not to write the project for us. It was used for these tasks:

- **Understanding.** Summarizing the subject and the Wikipedia articles above in
  simple English, and explaining Big O, Big Omega, Big Theta, stacks, and the
  meaning of the `rank` field.
- **Planning.** Proposing how to split the work between the two of us, the task
  lists, the day-by-day workflow, the folder structure, and the commit
  conventions.
- **Tests.** Helping to write test programs for parsing and for the 11
  operations.