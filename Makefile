NAME		= push_swap

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
INCLUDES	= -I.

RM			= rm -f

SRCS		= \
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
			lib/ft_strcmp.c \
			lib/ft_strlen.c \
			bench.c \
			bench_utils.c

OBJS		= $(SRCS:.c=.o)
HEADERS		= push_swap.h lib/ft_libft.h

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
