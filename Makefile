NAME = fractol

SRC = fractol.c math.c utils.c render.c events.c init.c

OBJ = $(SRC:.c=.o)

HEADER = fractol.h

MLX_DIR = ../minilibx-linux

MLX = $(MLX_DIR)/libmlx.a

XLIBS = -lX11 -lXext -lm

CC = cc
CFLAGS = -Wall -Wextra -Werror

all: $(MLX) $(NAME)

$(MLX):
	make -C $(MLX_DIR)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -I$(MLX_DIR) -c $< -o $@

$(NAME): $(OBJ) $(HEADER)
	$(CC) $(CFLAGS) $(OBJ) -L$(MLX_DIR) -lmlx $(XLIBS) -o $(NAME)

clean:
	rm -f $(OBJ)
	make -C $(MLX_DIR) clean

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re