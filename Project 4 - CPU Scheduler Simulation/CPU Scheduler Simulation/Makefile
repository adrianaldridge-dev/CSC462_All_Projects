CC = gcc
CFLAGS = -Wall -Wextra -Wno-unused-parameter -std=c99 -g

# Target executable name
TARGET = simulator

# Source files
SRCS = simulator.c queue.c scheduler.c
OBJS = $(SRCS:.c=.o)

# Default build target
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c scheduler.h scheduler_policy.h
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up build artifacts
clean:
	rm -f $(OBJS) $(TARGET)

# Phony targets
.PHONY: all clean
