#pragma once
#include "grid.h"
#include "block.h"
#include <vector>

using namespace std;

class Game
{
private:
    vector<Block> blocks;
    Block currentBlock;
    Block nextBlock;
    bool isBlockOutOfBounds();
    bool BlockFits();
    void LockBlock();
    void RotateBlock();
    void Restart();
    void UpdateScore(int lineCleared, int movedDownPoints);
    Block GetRandomBlock();
    vector<Block> GetAllBlocks();
    void MoveBlockLeft();
    void MoveBlockRight();
    Grid grid;
    Sound clearSound;
    Sound rotateSound;

public:
    Game();
    ~Game();
    void Draw();
    void MoveBlockDown();
    void HandleInput();
    bool gameOver;
    int score;
    Music music;
};