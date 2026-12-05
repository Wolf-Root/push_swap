NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror
RM = rm -f

<<<<<<< HEAD
LIBFT_SRCS = utils/Libft/ft_putnbr_fd.c \
             utils/Libft/ft_putchar_fd.c \
			 utils/Libft/ft_putstr_fd.c

SRCS = utils/ft_strcmp.c utils/parse_args.c utils/parse_int.c \
		utils/stack_utils.c utils/ft_disorder_calculation.c utils/ft_ranking.c \
		utils/sorting_algorithms/ft_sqrt_calculation.c \
		main.c $(LIBFT_SRCS)

=======
UTILS = utils/ft_strcmp.c utils/parse_args.c utils/parse_int.c utils/stack_utils.c
OPERATIONS = operations/push.c  operations/reverse.c  operations/rotate.c  operations/swap.c
SRCS = main.c $(UTILS) $(OPERATIONS)
HEADERS = includes/*.h
>>>>>>> origin/operations
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

<<<<<<< HEAD
%.o: %.c push_swap.h utils/Libft/libft.h
=======
%.o: %.c $(HEADERS)
>>>>>>> origin/operations
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re