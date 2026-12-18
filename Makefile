NAME		= libftprintf.a

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
AR			= ar rcs

SRCS		= ft_printf.c ft_conversions.c ft_print_nbrs.c
OBJS		= $(SRCS:.c=.o)

BONUS_SRCS	= ft_printf_bonus.c ft_conversions_bonus.c ft_print_nbrs_bonus.c
BONUS_OBJS	= $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	rm -f $(NAME)
	$(AR) $(NAME) $(OBJS)

bonus: .bonus

.bonus: $(BONUS_OBJS)
	rm -f $(NAME)
	$(AR) $(NAME) $(BONUS_OBJS)
	touch .bonus

%.o: %.c ft_printf.h ft_printf_bonus.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(BONUS_OBJS)

fclean: clean
	rm -f $(NAME) .bonus

re: fclean all

.PHONY: all clean fclean re bonus
