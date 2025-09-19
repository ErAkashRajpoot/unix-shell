CC=gcc
CFLAGS=-std=c11 -Wall -Wextra -g
SRC=src/shell.c
TARGET=shell

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
 
