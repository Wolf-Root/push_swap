# Function Documentation

Document every new function added to the project, including its **prototype** and a brief **description** of its purpose.

## Yaboualk — Functions

utils:

`int ft_strcmp(const char *s1, const char *s2)`:
    Compare two strings lexicographically. Returns 0 if equal, a negative
    value if s1 < s2, or a positive value if s1 > s2.

parse_args:

`static int	parse_flag(const char *arg, t_strategy *strategy)`:
    Check whether `arg` is a valid strategy flag. If so, store the matching
    strategy in `strategy` and return success; otherwise return failure.

`static int	handle_arg(char *arg, t_strategy *strategy, t_stack *a)`:
    Process a single argument: treat it as a flag if it matches one,
    otherwise parse it as an integer and append it to stack `a`.
    Return an error on invalid input or duplicates.

`int	parse_args(int argc, char **argv, t_strategy *strategy, t_stack *a)`:
    Entry point for argument parsing. Iterate over `argv`, delegating each
    argument to `handle_arg`. Fill stack `a` and set the selected strategy.
    Return an error if any argument is invalid.

parse_int:

`static int	in_range(long n, int sign)`:
    Check that the accumulated value `n`, with the given `sign`, fits within
    the `int` range (INT_MIN to INT_MAX). Used to detect overflow.

`static int	get_sign(const char *s, int *i)`:
    Read an optional leading '+' or '-' at position `*i`, advance the index
    past it, and return the sign (1 or -1).

`int	parse_int(const char *s, int *value)`:
    Convert string `s` to an `int` and store it in `value`. Reject empty
    strings, non-digit characters and out-of-range values. Return success
    or failure.

stack_utils:

`t_node	*node_new(int value)`:
    Allocate and initialize a new node holding `value`. Return NULL if
    allocation fails.

`int	stack_add_back(t_stack *s, int value)`:
    Create a node with `value` and append it to the end of stack `s`.
    Return failure if allocation fails.

`int	is_in_stack(t_stack *s, int value)`:
    Check whether `value` already exists in stack `s`. Used to detect
    duplicate inputs.

`void	stack_free(t_stack *s)`:
    Free every node in stack `s` and reset the stack to an empty state.

## Yfarhat — Functions
