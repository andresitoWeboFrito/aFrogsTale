NAME = mapGenerator

CC = gcc
FLAGS = -Wall -Wextra -Iinclude -g

SRC = 	src/main.c \
		src/utils.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	@ $(CC) $(OBJ) -o $(NAME)

%.o : %.c
	@ $(CC) $(FLAGS) -c $< -o $@

clean:
	@ rm -f $(OBJ)

fclean: clean
	@ rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re