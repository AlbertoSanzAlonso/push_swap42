NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror -g

SRCS = \
	push_swap.c \
	push_swap_utils.c \
	parsing.c \
	flags.c \
	stack_init.c \
	stack_utils.c \
	ops/push.c \
	ops/rotate.c \
	ops/swap.c \
	sort_algoritms/simple.c \
	sort_algoritms/medium.c \
	sort_algoritms/complex.c \
	lib/ft_calloc.c \
	lib/ft_split.c \
	lib/ft_strchr.c \
	lib/ft_strcmp.c \
	lib/ft_strdup.c \
	lib/ft_strlen.c \
	lib/ft_strtrim.c \
	bench.c \
	bench_utils.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
