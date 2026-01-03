#include "game.h"
#include "blocks.cpp"
#include <random>
#include "block.h"

using namespace std;

Game::Game()
{
    grid = Grid();
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
    gameOver = false;
    score = 0;         // Initialize score
    InitAudioDevice(); // Initialize audio device for sound effects
    music = LoadMusicStream("sounds/music.mp3");
    PlayMusicStream(music);                       // Play background music
    clearSound = LoadSound("sounds/clear.mp3");   // Load sound for clearing rows
    rotateSound = LoadSound("sounds/rotate.mp3"); // Load sound for rotating blocks
}

Game::~Game()
{
    UnloadSound(clearSound);
    UnloadSound(rotateSound);
    UnloadMusicStream(music); // Unload music stream when the game ends
    CloseAudioDevice();       // Close audio device when the game ends
}

bool Game::isBlockOutOfBounds()
{
    vector<Position> tiles = currentBlock.GetCellPosition();
    for (Position item : tiles)
    {
        if (grid.isCellOutOfBounds(item.row, item.col))
        {
            return true; // Block is out of bounds
        }
    }
    return false; // Block is within bounds
}

Block Game::GetRandomBlock()
{
    if (blocks.empty())
    {
        blocks = GetAllBlocks(); // Return an empty block if no blocks are available
    }
    int randomIndex = rand() % blocks.size();
    Block block = blocks[randomIndex];
    blocks.erase(blocks.begin() + randomIndex);
    return block;
}

vector<Block> Game::GetAllBlocks()
{
    return {
        LBlock(),
        JBlock(),
        IBlock(),
        OBlock(),
        SBlock(),
        TBlock(),
        ZBlock()};
}

void Game::Draw()
{
    grid.DrawCells();
    currentBlock.Draw(11, 11);
    nextBlock.Draw(270, 270);
}

void Game::HandleInput()
{
    int keyPressed = GetKeyPressed();
    if (gameOver && keyPressed != 0)
    {
        gameOver = false;
        Restart(); // Restart the game if any key is pressed when game is over
    }
    switch (keyPressed)
    {
    case KEY_LEFT:
        MoveBlockLeft(); // Move left
        break;
    case KEY_RIGHT:
        MoveBlockRight(); // Move right
        break;
    case KEY_DOWN:
        MoveBlockDown();   // Move down
        UpdateScore(0, 1); // Add points for moving down
        break;
    case KEY_UP:
        RotateBlock(); // Rotate the block
        break;
    default:
        break;
    }
}

void Game::MoveBlockLeft()
{
    if (!gameOver)
    {
        currentBlock.Move(0, -1);
        if (isBlockOutOfBounds() || !BlockFits())
        {
            currentBlock.Move(0, 1); // Undo move if out of bounds
        }
    }
}

void Game::MoveBlockRight()
{
    if (!gameOver)
    {
        currentBlock.Move(0, 1);
        if (isBlockOutOfBounds() || !BlockFits())
        {
            currentBlock.Move(0, -1); // Undo move if out of bounds
        }
    }
}

void Game::MoveBlockDown()
{
    if (!gameOver)
    {
        currentBlock.Move(1, 0);
        if (isBlockOutOfBounds() || !BlockFits())
        {
            currentBlock.Move(-1, 0); // Undo move if out of bounds
            LockBlock();              // Lock the block if it can't move down
        }
    }
}

void Game::RotateBlock()
{
    if (!gameOver)
    {
        currentBlock.Rotate();
        if (isBlockOutOfBounds() || !BlockFits())
        {
            currentBlock.UndoRotation(); // Undo rotation if out of bounds
        }
        else
        {
            PlaySound(rotateSound);
        }
    }
}

void Game::LockBlock()
{
    vector<Position> tiles = currentBlock.GetCellPosition();
    for (Position item : tiles)
    {
        grid.grid[item.row][item.col] = currentBlock.id; // Lock the block in the grid
    }
    currentBlock = nextBlock; // Move to the next block
    if (!BlockFits())
    {
        gameOver = true; // Set game over if the next block doesn't fit
        return;
    }
    nextBlock = GetRandomBlock();           // Get a new random block
    int rowsCleared = grid.ClearFullRows(); // Clear any full rows in the grid
    if (rowsCleared > 0)
    {
        PlaySound(clearSound);       // Play sound if rows are cleared
        UpdateScore(rowsCleared, 0); // Update the score based on cleared rows
    }
}

bool Game::BlockFits()
{
    vector<Position> tiles = currentBlock.GetCellPosition();
    for (Position item : tiles)
    {
        if (!grid.isCellEmpty(item.row, item.col))
        {
            return false; // Block does not fit
        }
    }
    return true; // Block fits within the grid
}

void Game::Restart()
{
    grid.Initialize();               // Reset the grid
    blocks = GetAllBlocks();         // Reset the blocks
    currentBlock = GetRandomBlock(); // Get a new random block
    nextBlock = GetRandomBlock();    // Get the next block
    score = 0;
}

void Game::UpdateScore(int lineCleared, int movedDownPoints)
{
    switch (lineCleared)
    {
    case 1:
        score += 100; // Single line cleared
        break;
    case 2:
        score += 300; // Double line cleared
        break;
    case 3:
        score += 500; // Triple line cleared
        break;
    case 4:
        score += 800; // Tetris (four lines cleared)
        break;
    default:
        break;
    }

    score += movedDownPoints; // Add points for moving down
}
