# -------------
# CONFIGURATION
# -------------

# Compiler and flags
CXX := g++
CXXFLAGS := -g -DDEBUG -Wall -Wextra -O2 -MMD -MP -std=c++20

# SFML libraries
SFML_LIBS := -lsfml-graphics -lsfml-window -lsfml-system # For audio: -lsfml-audio. For networking: -lsfml-network

# Name of the executable
EXECUTABLE := main

# Source folders
SRC_DIR := src
BUILD_DIR := build

# Find all cpp files in src/ and all subdirectories
FILE_CPP := $(shell find $(SRC_DIR) -name "*.cpp")

# Find all generated .d files
FILE_DEPENDENCIES := $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.d, $(FILE_CPP))

# Exclude files and folders
# FILE_CPP := $(filter-out $(SRC_DIR)/test/% $(SRC_DIR)/debug.cpp, $(FILE_CPP))

# Compiler file cpp to file object and puts them in build/
FILE_OBJECTS := $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(FILE_CPP))

.PHONY: all clean distclean

# -----
# RULES
# -----

all: $(EXECUTABLE)

# Make the executable
$(EXECUTABLE): $(FILE_OBJECTS)
	$(CXX) $(CXXFLAGS) $(FILE_OBJECTS) $(SFML_LIBS) -o $@

# Rule to compile .cpp files into .o files in build/
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Include dependencies (if they exist)
-include $(FILE_DEPENDENCIES)

# Clean
clean:
	if [ -d "$(BUILD_DIR)" ]; then find "$(BUILD_DIR)" -mindepth 1 -delete; fi
	rm $(EXECUTABLE)

# Distclean
distclean: clean
	rm -f *~