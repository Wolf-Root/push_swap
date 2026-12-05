NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror
RM = rm -f

UTILS = utils/ft_strcmp.c utils/parse_args.c utils/parse_int.c utils/stack_utils.c utils/ft_disorder_calculation.c utils/ft_ranking.c
LIBFT_SRCS = utils/Libft/ft_putnbr_fd.c utils/Libft/ft_putchar_fd.c utils/Libft/ft_putstr_fd.c
OPERATIONS = operations/push.c  operations/reverse.c  operations/rotate.c  operations/swap.c
SRCS = main.c $(UTILS) $(LIBFT_SRCS) $(OPERATIONS)
HEADERS = includes/*.h

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re