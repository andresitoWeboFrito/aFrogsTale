NAME = aFrogsTale

CC = gcc
FLAGS = -Wall -Wextra -Iinclude -g -isystem external
LIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

SRC = 	src/main.c \
		src/screens.c \
		src/common.c \
		src/game/map.c \
		src/game/render.c \
		src/game/utils.c \
		src/game/combat.c  \
		src/game/collisions.c \
		src/game/animations.c \
		src/game/animation_utils.c \
		src/game/enemies.c \
		src/game/init.c \
		src/game/player.c \
		src/game/coins.c \
		src/game/game.c \
		src/main_menu/main_menu.c \
		src/map_generator/generator.c \
		src/map_generator/generator_utils.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	@ $(CC) $(OBJ) $(LIBS) -o $(NAME)

%.o : %.c
	@ $(CC) $(FLAGS) -c $< -o $@

clean:
	@ rm -f $(OBJ)

fclean: clean
	@ rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
