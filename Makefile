CC = gcc
CFLAGS = -Wall -Wextra -Werror
TARGET = my_ls
SOURCE = my_ls.c

.PHONY: all fclean

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

fclean:
	rm -f $(TARGET)

re: all fclean