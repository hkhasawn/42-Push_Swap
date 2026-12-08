NAME		= push_swap

CC			= cc
CFLAGS		= -Wall -Wextra -Werror

SRCS		=	assign_index.c \
				disorder.c \
				ft_split.c \
				main.c \
				medium.c \
				original_ops.c \
				parse_flags.c \
				parsing_numbers.c \
				printerror.c \
				push_ops.c \
				rev_ops.c \
				rotate_ops.c \
				simple.c \
				stack.c \
				swap_ops.c \
				Utils.c \
				bench.c \
				adaptive.c \
				complex.c

OBJS		= $(SRCS:.c=.o)

RM			= rm -f

# ============================ RULES ============================ #

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
