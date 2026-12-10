CC = gcc
TARGET = forth.out
SRC = ./src/

all: $(TARGET)

$(TARGET): $(SRC)forth.c
	$(CC) $(SRC)forth.c -o $(TARGET)


.PHONY: clean
clean:
	rm $(TARGET)
