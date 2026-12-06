MAKEFLAGS	:= --silent
NAME	:= rush-02
COMPILE	:= cc
CFLAGS	:= -Wall -Wextra -Werror -g

SRC		:= src
INCLUDE	:= include

INCLUDES	:= -I$(INCLUDE)
SRCS	:= $(SRC)/main.c

all: $(NAME)

$(NAME): $(SRCS)
	printf "Program compiled!\n"
	$(COMPILE) $(CFLAGS) $(SRCS) $(INCLUDES) -o $(NAME)

fclean:
	printf "Program removed!\n"
	rm -rf $(NAME)

.PHONY: all, clean
