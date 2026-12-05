# ============================================================
# CS 201 - Project 3: Hospital Simulation
# Makefile (C++17 + SFML)
#
# Usage:
#   make          build the executable (bin/hospital_sim)
#   make run      build and run the simulation
#   make debug    rebuild with debug symbols and no optimization
#   make clean    remove build artifacts
#
# SFML install:
#   Ubuntu/Debian: sudo apt install libsfml-dev
#   macOS (brew):  brew install sfml
#   Windows:       use MSYS2 (pacman -S mingw-w64-x86_64-sfml)
# ============================================================

CXX      := g++
TARGET   := hospital_sim

SRC_DIR  := src
INC_DIR  := include
OBJ_DIR  := build
BIN_DIR  := bin

CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O2 -I$(INC_DIR)
# -MMD -MP generates .d dependency files so header edits trigger rebuilds
DEPFLAGS := -MMD -MP
LDLIBS   := -lsfml-graphics -lsfml-window -lsfml-system

# macOS with Homebrew: SFML lives outside the default search paths
ifeq ($(shell uname -s),Darwin)
    SFML_PREFIX := $(shell brew --prefix sfml 2>/dev/null)
    ifneq ($(SFML_PREFIX),)
        CXXFLAGS += -I$(SFML_PREFIX)/include
        LDLIBS   := -L$(SFML_PREFIX)/lib $(LDLIBS)
    endif
endif

# Use one SFML install for both headers and libraries. If SFML lives in
# /usr/local (e.g. SFML 3), link against it too; override with: make SFML_DIR=/path
SFML_DIR ?= $(if $(wildcard /usr/local/include/SFML/Config.hpp),/usr/local,)
ifneq ($(SFML_DIR),)
    CXXFLAGS += -I$(SFML_DIR)/include
    LDLIBS   := -L$(SFML_DIR)/lib -Wl,-rpath,$(SFML_DIR)/lib $(LDLIBS)
endif

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all run debug clean

all: $(BIN_DIR)/$(TARGET)

# Link
$(BIN_DIR)/$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CXX) $(OBJS) -o $@ $(LDLIBS)
	@echo "Built $@"

# Compile each .cpp into build/*.o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

# Create output directories if missing
$(OBJ_DIR) $(BIN_DIR):
	mkdir -p $@

# Run from the project root so relative paths like data/patients.csv work
run: all
	./$(BIN_DIR)/$(TARGET)

# Debug build: symbols, no optimization (use with gdb/valgrind)
debug: CXXFLAGS := $(filter-out -O2,$(CXXFLAGS)) -g -O0
debug: clean all

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

# Pull in auto-generated header dependencies
-include $(DEPS)