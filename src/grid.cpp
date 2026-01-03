#include <iostream>
#include "grid.h"
#include "colors.h"

using namespace std;

Grid::Grid()
{
    numRows = 20;
    numCols = 10;
    cellSize = 30;
    Initialize();
    colors = GetCellColors(); // Initialize colors from the colors module
};

void Grid::Initialize()
{
    for (int i = 0; i < numRows; i++)
    {
        for (int j = 0; j < numCols; j++)
        {
            grid[i][j] = 0; // Initialize all cells to 0
        }
    }
}

void Grid::Print()
{
    for (int i = 0; i < numRows; i++)
    {
        for (int j = 0; j < numCols; j++)
        {
            cout << grid[i][j] << " ";
        }
        cout << endl;
    }
}

bool Grid::isCellOutOfBounds(int row, int col)
{
    return (row < 0 || row >= numRows || col < 0 || col >= numCols);
}

bool Grid::isCellEmpty(int row, int col)
{
    if(grid[row][col] == 0)
    {
        return true; // Cell is empty
    }
    return false;
}

int Grid::ClearFullRows()
{
    int completed = 0;
    for(int i = numRows - 1; i >= 0; i--)
    {
        if(isRowFull(i))
        {
            ClearRow(i); // Clear the full row
            completed++; // Increment the count of cleared rows
        }
        else if(completed > 0)
        {
            MoveRowsDown(i, completed); // Move rows down if any rows were cleared
        }
    }
    return completed; // Return the number of rows cleared
}

bool Grid::isRowFull(int row)
{
    for(int col = 0; col < numCols; col++)
    {
        if(grid[row][col] == 0)
        {
            return false; // Row is not full
        }
    }
    return true;
}

void Grid::ClearRow(int row)
{
    for(int col = 0; col < numCols; col++)
    {
        grid[row][col] = 0; // Clear the row
    }
}

void Grid::MoveRowsDown(int row , int numRowsToMove)
{
    for(int col = 0; col < numCols; col++)
    {
        grid[row + numRowsToMove][col] = grid[row][col]; // Move the row down
        grid[row][col] = 0; // Clear the original row
    }
}

void Grid::DrawCells()
{
    // colors = GetCellColors();
    for (int i = 0; i < numRows; i++)
    {
        for (int j = 0; j < numCols; j++)
        {
            Color cellColor = colors[grid[i][j]];
            DrawRectangle(j * cellSize + 11, i * cellSize + 11, cellSize - 1, cellSize - 1, cellColor);
        }
    }
}