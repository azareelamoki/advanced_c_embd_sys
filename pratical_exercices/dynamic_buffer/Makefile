CC = gcc

CFLAGS = -Wall -Wextra -Werror -pedantic -std=c11 -g -O0

TARGET = dynamic_buffer_test

SRC = dynamic_buffer.c test/test_dynamic_buffer.c

HEADERS = dynamic_buffer.h

OBJ = $(SRC:.c=.o)

$(OBJ): $(HEADERS)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

#Utilisation de variables automatiques
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean