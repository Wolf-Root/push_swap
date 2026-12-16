NAME = push_swap
BONUS_NAME = checker

CC = cc
CFLAGS = -Wall -Wextra -Werror
RM = rm -f

UTILS = utils/parse_args.c utils/parse_int.c utils/stack_utils.c  \
		utils/ft_initialize.c utils/is_sorted.c

LIBFT = utils/libft/ft_split.c utils/libft/ft_strlen.c \
		utils/libft/ft_substr.c utils/libft/ft_bzero.c utils/libft/ft_strcmp.c

FT_PRINTF = utils/ft_printf/ft_printf.c utils/ft_printf/ft_printf_utils.c

ALGORITHMS = algorithms/adaptive_algorithm.c algorithms/algorithm_selection.c \
			algorithms/complex_algorithm.c algorithms/ft_sqrt_calculation.c \
			algorithms/medium_chunk_based.c algorithms/simple.c algorithms/sort_under_six.c

OPERATIONS = operations/push.c operations/reverse.c \
			operations/rotate.c operations/swap.c

SRCS = main.c $(UTILS) utils/ft_disorder_calculation.c utils/ft_ranking.c utils/bench.c $(LIBFT) $(FT_PRINTF) $(ALGORITHMS) $(OPERATIONS)
BONUS_SRCS = bonus/checker.c $(UTILS) $(LIBFT) $(FT_PRINTF) $(OPERATIONS)

OBJS = $(SRCS:.c=.o)
BONUS_OBJS = $(BONUS_SRCS:.c=.o)

HEADERS = includes/ft_printf.h includes/libft.h includes/push_swap.h

all: $(NAME)
bonus: $(BONUS_NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(BONUS_NAME): $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) -o $(BONUS_NAME)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS) $(BONUS_OBJS)

fclean: clean
	$(RM) $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus clean fclean re
