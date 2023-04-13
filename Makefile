CC = gcc
TARGET = my_ls
CFLAGS = -Wall -Wextra -Werror
SOURCE = my_ls.c

.PHONY: all fclean

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

fclean:
	rm -f $(TARGET)

re: all fclean