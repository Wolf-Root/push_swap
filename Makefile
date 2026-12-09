
NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror
DEBUG_FLAGS = -fsanitize=address
RM = rm -f

# SRCS
UTILS = utils/ft_strcmp.c utils/parse_args.c utils/parse_int.c utils/stack_utils.c utils/ft_disorder_calculation.c utils/ft_ranking.c

LIBFT = utils/libft/ft_split.c utils/libft/ft_strlen.c utils/libft/ft_substr.c

FT_PRINTF = utils/ft_printf/ft_printf.c utils/ft_printf/ft_printf_utils.c

ALGORITHMS = utils/sorting_algorithms/adaptive_algorithm.c utils/sorting_algorithms/algorithm_checker.c utils/sorting_algorithms/algorithm_selection.c \
				utils/sorting_algorithms/complex_algorithm.c utils/sorting_algorithms/ft_sqrt_calculation.c \
				utils/sorting_algorithms/medium_chunk_based.c utils/sorting_algorithms/simple_algorithm.c

OPERATIONS = operations/push.c  operations/reverse.c  operations/rotate.c  operations/swap.c

SRCS = main.c $(UTILS) $(LIBFT) $(FT_PRINTF) $(OPERATIONS) $(ALGORITHMS)

HEADERS = includes/*.h

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

debug: CFLAGS += $(DEBUG_FLAGS)
debug: re

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all debug clean fclean re
