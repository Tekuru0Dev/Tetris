#pragma once
#include <iostream>
#include <map>
#include <vector>
#include "position.h"
#include "grid.h"

using namespace std;

class Block
{
private:
    int cellSize;
    int rotationState;
    vector<Color> colors; // Vector to hold colors for the block
    int rowOffset;
    int columnOffset;

public:
    Block();
    void Draw(int offsetX, int offsetY); // Draw the block with optional offsets
    void Move(int row, int columns);
    vector<Position> GetCellPosition();
    int id;                          // Unique identifier for the block
    map<int,vector<Position>> cells;
    void Rotate();
    void UndoRotation();
    // Map of shape IDs to their coordinates
};