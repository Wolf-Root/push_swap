NAME = push_swap
CC = cc
CFLAG = -Wall -Wextra -Werror
AR = ar -rcs
RM = rm -f

SRCS = *.c
OBJS = $(SRCS:.c=.o)

all: $(name)

$(name): $(OBJS)
	$(AR) $(NAME) $(OBJS)

%.o: %.c push_swap.h
	$(CC) $(CFLAG) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re