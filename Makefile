MAKEFLAGS	:= --silent
NAME	:= rush-02
COMPILE	:= cc
CFLAGS	:= -Wall -Wextra -Werror -g

SRCS	:= main.c

all: $(NAME)

$(NAME): $(SRCS)
	printf "Program compiled!\n"
	$(COMPILE) $(CFLAGS) $(SRCS) -o $(NAME)

fclean:
	printf "Program removed!\n"
	rm -rf $(NAME)

.PHONY: all, clean
