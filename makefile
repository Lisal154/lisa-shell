CC      := gcc
CFLAGS  := -Wno-implicit-function-declaration -Wall -Wextra -Iinclude -lm

# Gather all .c files inside src/
SRCS    := $(wildcard src/*.c)
# Convert src/file.c -> src/file.o
OBJS    := $(SRCS:.c=.o)
TARGET  := ls

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@

# Pattern rule to compile .c files inside src/ into .o files
src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -f $(OBJS) $(TARGET)

.PHONY: all clean
