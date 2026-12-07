
NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror
DEBUG_FLAGS = -fsanitize=address
RM = rm -f

LIBFT_SRCS = utils/Libft/ft_putnbr_fd.c \
             utils/Libft/ft_putchar_fd.c \
             utils/Libft/ft_putstr_fd.c

ALGORITHMS_SRCS = utils/sorting_algorithms/ft_sqrt_calculation.c \
                  utils/sorting_algorithms/medium_chunk_based.c \
                  utils/sorting_algorithms/adaptive_algorithm.c \
                  utils/sorting_algorithms/simple_algorithm.c \
                  utils/sorting_algorithms/complex_algorithm.c \
                  utils/sorting_algorithms/algorithm_selection.c \
                  utils/sorting_algorithms/algorithm_checker.c

OPERATIONS_SRCS = operations/push.c \
                  operations/reverse.c \
                  operations/rotate.c \
                  operations/swap.c

UTILS_SRCS = utils/ft_strcmp.c \
             utils/parse_args.c \
             utils/parse_int.c \
             utils/stack_utils.c \
             utils/ft_disorder_calculation.c \
             utils/ft_ranking.c

SRCS = main.c $(LIBFT_SRCS) $(UTILS_SRCS) \
       $(OPERATIONS_SRCS) $(ALGORITHMS_SRCS)

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h utils/Libft/libft.h
	$(CC) $(CFLAGS) -c $< -o $@

debug: CFLAGS += $(DEBUG_FLAGS)
debug: re

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all debug clean fclean re
