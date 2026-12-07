MAKEFLAGS	:= --silent
NAME		:= rush-02
COMPILE		:= cc
CFLAGS		:= -Wall -Wextra -Werror -g

SRC			:= src
INCLUDE		:= include

INCLUDES	:= -I$(INCLUDE)
SRCS		:= $(SRC)/main.c \
			   $(SRC)/utils/utils.c \
			   $(SRC)/utils/buffer.c \
			   $(SRC)/parser/args.c \
			   $(SRC)/parser/read_file.c \
			   $(SRC)/parser/lexer.c \
			   $(SRC)/parser/parser.c \
			   $(SRC)/parser/dict.c \
			   $(SRC)/interpreter/interpreter.c \
			   $(SRC)/visualization/output.c
OBJ			:= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	printf "Program compiled!\n"
	$(COMPILE) $(CFLAGS) $(OBJ) -o $(NAME)

$(OBJ): $(INCLUDE)/rush02.h

%.o: %.c
	$(COMPILE) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	printf "Program removed!\n"
	rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re
