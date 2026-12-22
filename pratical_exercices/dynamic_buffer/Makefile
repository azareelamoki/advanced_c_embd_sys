
SRC = dynamic_buffer.c test/test_dynamic_buffer.c

all: exe

exe:  $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

CC = gcc
CFLAGS = -Wall -Wextra -Werror -pedantic -std=c11 -g -O0
TARGET = exe