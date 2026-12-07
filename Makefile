CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic
TARGET = acc
SOURCE = src/main.c

all:
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET)

clean:
	rm -f $(TARGET)
