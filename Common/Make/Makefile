CC=g++
STD=-std=c++17
CFLAGS=-Wall -Wextra
INC_PATH=-I"../libs/" -I $(DEPTH)"/Common/libs/" $(addprefix -I, $(wildcard ./src/*/))
SRC=$(wildcard src/**/*.cpp) $(wildcard src/*.cpp)
LFLAGS=-lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer -llua5.3 -ltinyxml2
ASAN=-fsanitize=address
EXEC=intro

build:
	$(CC) $(CFLAGS) $(STD) $(INC_PATH) $(SRC) $(LFLAGS) -o $(EXEC)

asan:
	$(CC) $(ASAN) $(CFLAGS) $(STD) $(INC_PATH) $(SRC) $(LFLAGS) -o $(EXEC)

run:
	./$(EXEC)

clean:
	rm -f $(EXEC)

.PHONY: build asan run clean

