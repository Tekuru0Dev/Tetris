#include <iostream>
#include <raylib.h>
#include "game.h"
#include "colors.h"

using namespace std;

double lastUpdateTime = 0;

bool EventTriggered(double interval)
{
    double currentTime = GetTime();
    if (currentTime - lastUpdateTime >= interval)
    {
        lastUpdateTime = currentTime;
        return true; // Event triggered
    }
    return false;
}

int main()
{

    // Initialize the window
    InitWindow(500, 620, "Tetris Game");
    SetTargetFPS(60); // Set the game to run at 60 frames per second

    Font font = LoadFontEx("font/Noxis.otf", 64, 0, 0); // Load a custom font

    Game game = Game();

    while (WindowShouldClose() == false)
    {
        UpdateMusicStream(game.music); // Update the music stream
        game.HandleInput();
        if (EventTriggered(0.5))
        {
            game.MoveBlockDown();
        }

        BeginDrawing();
        ClearBackground(darkBlue);
        DrawTextEx(font, "Score", {365, 15}, 38, 2, WHITE);
        DrawTextEx(font, "Next", {370, 175}, 38, 2, WHITE);
        if (game.gameOver)
        {
            DrawTextEx(font, "GAME OVER", {320, 450}, 18, 2, WHITE);
        }
        DrawRectangleRounded({320, 55, 170, 60}, 0.3, 6, lightBlue);

        char scoreText[10];
        sprintf(scoreText, "%d", game.score);
        Vector2 textSize = MeasureTextEx(font, scoreText, 38, 2);

        DrawTextEx(font, scoreText, {320 + (170 - textSize.x) / 2, 65}, 38, 2, WHITE);
        DrawRectangleRounded({320, 215, 170, 180}, 0.3, 6, lightBlue);
        game.Draw();
        EndDrawing();
    }

    return 0;
}