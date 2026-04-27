# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall -Wextra -I./header

# Source files
SRC = $(wildcard ./c/*.c)
SRC += ./main.c

# Header files
HDR = $(wildcard ./header/*.h)

# Output executable
TARGET = main

# Build target
all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

# Clean up build files
clean:
	rm -rf build
	rm -f $(TARGET)
	rm -f *.o
	rm -f *.out
	rm -f *.exe
	rm -f *.a
	rm -f *.so
	rm -f *.dll
	rm -f *.dSYM
	rm -f *.pdb
	rm -f *.ilk
	rm -f *.idb
	rm -f *.lib
	rm -f *.exp

# Phony targets
.PHONY: all clean
