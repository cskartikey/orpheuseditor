CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c99
TARGET = orpheus
SOURCES = main.c editor.c terminal.c display.c input.c
OBJECTS = $(SOURCES:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean 