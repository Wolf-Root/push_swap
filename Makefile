NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror
RM = rm -f

UTILS = utils/ft_strcmp.c utils/parse_args.c utils/parse_int.c utils/stack_utils.c utils/ft_disorder_calculation.c utils/ft_ranking.c
FT_PRINTF_SRCS = utils/ft_printf/ft_printf.c utils/ft_printf/ft_printf_utils.c
OPERATIONS = operations/push.c  operations/reverse.c  operations/rotate.c  operations/swap.c
SRCS = main.c $(UTILS) $(FT_PRINTF_SRCS) $(OPERATIONS)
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