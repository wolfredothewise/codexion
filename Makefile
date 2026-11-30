NAME = codexion

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread

INC_DIR = includes
SRC_DIR = src
OBJ_DIR = obj

SRCS = main.c \
	parser.c \
	init_structs.c \
	ft_clean_error.c \
	monitor.c \
	coder.c \
	coder_aux.c \
	dongle.c \
	dongle_aux.c \
	scheduler.c

OBJS = $(SRCS:%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(INC_DIR)/codexion.h
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re