# Compiler and flags
CC = gcc
CFLAGS = -O3 -march=native -Wall -Wextra -Werror -Wshadow -Wconversion -Wstrict-prototypes -fanalyzer -D_FORTIFY_SOURCE=3 -fstack-protector-strong
TARGET = mkfill
SRC = mkfill.c

# Default target: build and strip
all: $(TARGET) strip

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

# Strip debug symbols for final release
strip: $(TARGET)
	strip -s $(TARGET)

# Clean up build artifacts
clean:
	rm -f $(TARGET)

# Phony targets
.PHONY: all strip clean
