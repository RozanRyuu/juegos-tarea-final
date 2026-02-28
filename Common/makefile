# Compiler settings
CC=g++
STD=-std=c++17
CFLAGS=-Wall -Wextra

ifndef DEPTH
DEPTH=../
endif

# Include paths
INC_PATH=-I$(DEPTH)Common/libs/ -I./$(SRC_PATH)/ $(addprefix -I, $(shell find $(SRC_PATH) -type d))


# Directories and source files
SRC_PATH=src
OBJ_DIR=build


# Find all source files in the source directory
SRC=$(shell find $(SRC_PATH) -name "*.cpp")


# Convert source file paths to corresponding object file paths
OBJ=$(SRC:$(SRC_PATH)/%.cpp=$(OBJ_DIR)/%.o)


# Libraries for linking
LFLAGS=-lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer -llua5.3 -ltinyxml2

# Sanitizer option
ASAN=-fsanitize=address

FLAGS=$(CFLAGS) $(STD)


# Default executable name
ifndef EXEC
EXEC=program
endif


all: build

.PHONY: all build asan run clean

# The final build target, depends on object files
build: $(OBJ)
	$(CC) $(CFLAGS) $(STD) $(OBJ) $(LFLAGS) -o $(EXEC)

# Rule for compiling .cpp files to .o files
$(OBJ_DIR)/%.o: $(SRC_PATH)/%.cpp
	mkdir -p $(dir $@)
	$(CC) -c $(CFLAGS) $(STD) $(INC_PATH) -MMD $< -o $@


# AddressSanitizer build
asan: CFLAGS += $(ASAN)
asan: clean build

run:
	echo >> log.md
	echo -n "# " >> log.md
	date >> log.md
	echo >> log.md
	./$(EXEC) >> log.md

# Clean target to remove build artifacts
clean:
	rm -rf $(EXEC) $(OBJ_DIR)/

-include $(OBJ:.o=.d)