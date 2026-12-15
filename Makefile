NAME = push_swap
BONUS_NAME = checker

CC = cc
CFLAGS = -Wall -Wextra -Werror
RM = rm -f

UTILS = utils/parse_args.c utils/parse_int.c utils/stack_utils.c utils/ft_disorder_calculation.c \
		utils/ft_ranking.c utils/bench.c utils/ft_initialize.c utils/is_sorted.c

LIBFT = utils/libft/ft_split.c utils/libft/ft_strlen.c \
		utils/libft/ft_substr.c utils/libft/ft_bzero.c utils/libft/ft_strcmp.c

FT_PRINTF = utils/ft_printf/ft_printf.c \
			utils/ft_printf/ft_printf_utils.c

ALGORITHMS = algorithms/adaptive_algorithm.c algorithms/algorithm_selection.c \
			algorithms/complex_algorithm.c algorithms/ft_sqrt_calculation.c \
			algorithms/medium_chunk_based.c algorithms/simple.c algorithms/sort_three.c
			

OPERATIONS = operations/push.c operations/reverse.c \
			operations/rotate.c operations/swap.c

BONUS = bonus/checker.c

SRCS = main.c $(UTILS) $(LIBFT) $(FT_PRINTF) $(OPERATIONS) $(ALGORITHMS)

UTILS_OBJS = $(UTILS:.c=.o) $(LIBFT:.c=.o) $(FT_PRINTF:.c=.o) $(OPERATIONS:.c=.o)
ALGORITHMS_OBJS = $(ALGORITHMS:.c=.o)

HEADERS = includes/push_swap.h utils/ft_printf/ft_printf.h utils/libft/libft.h

BONUS_OBJS = $(BONUS:.c=.o)

all: $(NAME)

bonus: $(BONUS_NAME)

$(NAME): main.o $(UTILS_OBJS) $(ALGORITHMS_OBJS)
	$(CC) $(CFLAGS) main.o $(UTILS_OBJS) $(ALGORITHMS_OBJS) -o $(NAME)

$(BONUS_NAME): $(BONUS_OBJS) $(UTILS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) $(UTILS_OBJS) -o $(BONUS_NAME)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) main.o $(UTILS_OBJS) $(ALGORITHMS_OBJS) $(BONUS_OBJS)

fclean: clean
	$(RM) $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus clean fclean re
