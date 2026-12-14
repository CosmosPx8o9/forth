PLATFORM ?= linux-x86_64

ifeq ($(PLATFORM), windows-x86_64)
	CC := x86_64-w64-mingw32-gcc
	LDFLAG := -static
	EXT := .exe
else
	CC = gcc
	LDFLAG :=
	EXT := .out
endif

TARGET = forth$(EXT)
CFLAG = -O2 -Wall -Wextra
SRC = ./src/
STD = -std=c23

all: $(TARGET)

debug: CFLAG = -O0 -Wall -Wextra -g
debug: $(TARGET)

$(TARGET): $(SRC)forth.c
	$(CC) $(STD) $(SRC)optn.c $(SRC)forth.c -o $(TARGET) $(CFLAG)


.PHONY: clean
clean:
	rm $(TARGET)
