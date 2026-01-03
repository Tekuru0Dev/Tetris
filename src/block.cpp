#include "block.h"
#include "colors.h"
using namespace std;

Block::Block()
{
    cellSize = 30;
    rotationState = 0;
    colors = GetCellColors(); // Initialize colors from the colors module
    rowOffset = 0;
    columnOffset = 0;
}

void Block::Draw(int offsetX, int offsetY){
    vector<Position> tiles = GetCellPosition();

    for(Position item : tiles)
    {
        DrawRectangle(item.col * cellSize + offsetX, item.row * cellSize + offsetY, cellSize - 1, cellSize - 1, colors[id]);
    }
}

void Block::Move(int rows , int columns){
    rowOffset += rows;
    columnOffset += columns;
}

vector<Position> Block::GetCellPosition(){
    vector<Position> tiles = cells[rotationState];
    vector<Position> movedTiles;
    for(Position item : tiles)
    {
        Position newPos = Position(item.row + rowOffset,item.col + columnOffset);
        movedTiles.push_back(newPos);
    }
    return movedTiles;
}

void Block::Rotate(){
    rotationState++;
    if(rotationState >= (int)cells.size())
    {
        rotationState = 0; // Reset to first rotation state
    }
}

void Block::UndoRotation(){
    rotationState--;
    if(rotationState < 0)
    {
        rotationState = cells.size() - 1; // Wrap around to last rotation state
    }
}