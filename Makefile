# Compiler and Flags
CC = gcc
CFLAGS = -Iinclude -Wall -Wextra
LIBS = -pthread -lcurl

# Directories
SRC_DIR = src
BUILD_DIR = build
LOG_DIR = logs

# Source files and Object files
SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/engine.c $(SRC_DIR)/parser.c $(SRC_DIR)/auditor.c
OBJS = $(SRCS:.c=.o)
TARGET = $(BUILD_DIR)/ghost-trace

# Default rule: Build the project
all: prepare $(TARGET)

# Create necessary directories
prepare:
	mkdir -p $(BUILD_DIR) $(LOG_DIR)

# Link the executable
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LIBS)

# Compile source files into object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up build artifacts
clean:
	rm -f $(SRC_DIR)/*.o $(TARGET)
	rm -rf $(BUILD_DIR)

# Run the auditor (Usage: make run USER=swastik)
run: all
	./$(TARGET) $(USER)