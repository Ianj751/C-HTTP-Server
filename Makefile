# Project configuration
PROJECT_NAME = http-server
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
DEBUG_CFLAGS = -Wall -Wextra -std=c99 -g -DDEBUG
LDFLAGS = 
LIBS = 

# Directories
SRC_DIR = src
INCLUDE_DIR = include
TARGET_DIR = target
OBJ_DIR = $(TARGET_DIR)/obj
DEBUG_OBJ_DIR = $(TARGET_DIR)/debug_obj

# Source files
SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEBUG_OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(DEBUG_OBJ_DIR)/%.o)

# Target executables
TARGET = $(TARGET_DIR)/$(PROJECT_NAME)
DEBUG_TARGET = $(TARGET_DIR)/$(PROJECT_NAME)_debug

# Include directories
INCLUDES = -I$(INCLUDE_DIR)

# Default target
.PHONY: all
all: $(TARGET)

# Release build
$(TARGET): $(OBJECTS) | $(TARGET_DIR)
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS) $(LIBS)
	@echo "Release build complete: $@"

# Debug build
.PHONY: debug
debug: $(DEBUG_TARGET)

$(DEBUG_TARGET): $(DEBUG_OBJECTS) | $(TARGET_DIR)
	$(CC) $(DEBUG_OBJECTS) -o $@ $(LDFLAGS) $(LIBS)
	@echo "Debug build complete: $@"

# Compile source files for release
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Compile source files for debug
$(DEBUG_OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(DEBUG_OBJ_DIR)
	$(CC) $(DEBUG_CFLAGS) $(INCLUDES) -c $< -o $@

# Create directories
$(TARGET_DIR):
	mkdir -p $(TARGET_DIR)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(DEBUG_OBJ_DIR):
	mkdir -p $(DEBUG_OBJ_DIR)

# Run the application
.PHONY: run
run: $(TARGET)
	@echo "Running $(PROJECT_NAME)..."
	./$(TARGET)

# Run debug version
.PHONY: run-debug
run-debug: $(DEBUG_TARGET)
	@echo "Running $(PROJECT_NAME) (debug)..."
	./$(DEBUG_TARGET)

# Clean build files
.PHONY: clean
clean:
	@echo "Cleaning build files..."
	rm -rf $(TARGET_DIR)




# Show help
.PHONY: help
help:
	@echo "Available targets:"
	@echo "  all        - Build release version (default)"
	@echo "  debug      - Build debug version with symbols"
	@echo "  run        - Build and run release version"
	@echo "  run-debug  - Build and run debug version"
	@echo "  clean      - Remove all build files"
	
	@echo "  help       - Show this help message"

# Print project info
.PHONY: info
info:
	@echo "Project: $(PROJECT_NAME)"
	@echo "Compiler: $(CC)"
	@echo "CFLAGS: $(CFLAGS)"
	@echo "Sources: $(SOURCES)"
	@echo "Target: $(TARGET)"

# Force rebuild
.PHONY: rebuild
rebuild: clean all