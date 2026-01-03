# Compiler and options
CXX = g++
CXXFLAGS = -std=c++17 -Wall -g

# All source files in src/
SRC = $(wildcard src/*.cpp)

# Output
OUT = tetris.exe

# Libraries for raylib + Windows
LIBS = -lraylib -lwinmm -lgdi32

# Build
all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(OUT) $(LIBS)

# Clean
clean:
	rm -f $(OUT)
