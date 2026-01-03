#pragma once // only include once
#include <iostream>
#include <raylib.h>
#include <vector>

using namespace std;

class Grid
{
private:
    int numRows;
    int numCols;
    int cellSize;
    vector<Color> colors; // Vector to hold colors for each cell
    bool isRowFull(int row);
    void ClearRow(int row);
    void MoveRowsDown(int row , int numRowsToMove);

public:
    Grid();
    void Initialize();
    void DrawCells();
    void Print();
    bool isCellOutOfBounds(int row, int col);
    bool isCellEmpty(int row, int col);
    int ClearFullRows(); // Clear full rows and return the number of rows cleared
    int grid[20][10]; // 20 rows and 10 columns for Tetris grid
};
