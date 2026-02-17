# Variables
NAME = philo
CC = gcc
CFLAGS = -Wall -Wextra -Werror -pthread

# Dossiers
SRC_DIR = src
INC_DIR = includes

# Fichiers sources (exactement tes fichiers actuels)
SRCS = main.c \
       $(SRC_DIR)/utils/utils.c \
       $(SRC_DIR)/utils/utils_time.c \
       $(SRC_DIR)/utils/clean.c \
       $(SRC_DIR)/init_philo.c \
       $(SRC_DIR)/routine.c \

OBJS = $(SRCS:.c=.o)

# Règles
all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all
