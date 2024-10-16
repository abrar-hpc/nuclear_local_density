# Directories
SRC_DIR = src
TEST_DIR = tests
BUILD_DIR = build
INCLUDE_DIR = include

# Compiler
CC = g++
CFLAGS = -Wall -Werror -std=c++14 -O2 -I$(INCLUDE_DIR)

# Linker flags
LDFLAGS = -larmadillo -lopenblas -llapack

# Target executable
TARGET = $(BUILD_DIR)/main

# Source and object files (excluding main.cpp for testing)
SOURCES = $(filter-out $(SRC_DIR)/main.cpp, $(wildcard $(SRC_DIR)/*.cpp))
OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)

# Google Test configuration (via pkg-config)
GTEST_CFLAGS = $(shell pkg-config --cflags gtest)
GTEST_LIBS = $(shell pkg-config --libs gtest)

# Test source and object files
TEST_SOURCES = $(wildcard $(TEST_DIR)/*_test.cpp)
TEST_OBJECTS = $(TEST_SOURCES:$(TEST_DIR)/%.cpp=$(BUILD_DIR)/%.o)
TEST_EXECUTABLES = $(TEST_OBJECTS:$(BUILD_DIR)/%.o=$(BUILD_DIR)/%)

# Default target: Build the main program
all: $(TARGET)

# Link the target executable
$(TARGET): $(OBJECTS) $(BUILD_DIR)/main.o
	@mkdir -p $(BUILD_DIR)
	$(CC) $(BUILD_DIR)/main.o $(OBJECTS) -o $@ $(LDFLAGS)

# Compile main.cpp separately (since it's only part of the main program)
$(BUILD_DIR)/main.o: $(SRC_DIR)/main.cpp
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Compile source files (excluding main.cpp)
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Compile test source files
$(BUILD_DIR)/%.o: $(TEST_DIR)/%.cpp
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(GTEST_CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Link test executables
$(BUILD_DIR)/%: $(BUILD_DIR)/%.o $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^ $(GTEST_LIBS) -lpthread

# Run all tests
test: $(TEST_EXECUTABLES)
	@echo "Running tests..."
	@for test_exec in $(TEST_EXECUTABLES); do \
		echo "Running $$test_exec..."; \
		$$test_exec; \
	done

# Generate the documentation
doc: Doxyfile
	@echo "Generating documentation..."
	doxygen Doxyfile

# Install dependencies
install:
	@echo "Updating package list"
	sudo apt-get update
	@echo "Installing Doxygen and graphviz"
	sudo apt install doxygen graphviz
	@echo "Installing miscellaneous packages"
	sudo apt install ffmpeg cmake pkg-config
	@echo "Installing Google Test"
	sudo apt install libgtest-dev
	@(cd /usr/src/googletest && sudo cmake . && sudo make)

# Clean up build directory
clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean test doc install
