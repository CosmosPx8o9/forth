CC = gcc
TARGET = forth.out
CFLAG = -O2 -Wall -Wextra
SRC = ./src/
STD = -std=c23

all: $(TARGET)

debug: CFLAG = -O0 -Wall -Wextra -g
debug: $(TARGET)

$(TARGET): $(SRC)forth.c
	$(CC) $(STD) $(SRC)forth.c -o $(TARGET) $(CFLAG)


.PHONY: clean
clean:
	rm $(TARGET)
