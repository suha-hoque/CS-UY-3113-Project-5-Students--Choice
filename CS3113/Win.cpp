/**
* Author: Suha Hoque
* Assignment: Student’s Choice
* Date due: 2026-24-04, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Scene.h"
#include "Win.h"

extern int gCoinsCollected;

Win::Win() : Scene{{0.0f}, "#000000"} {}

Win::Win(Vector2 origin, const char *bgHexCode) : Scene{origin, bgHexCode} {}

Win::~Win() { shutdown(); }

void Win::initialise()
{
    mGameState.nextSceneID = -1;
    mGameState.player = nullptr;
    mGameState.map = nullptr;
    mGameState.coins = nullptr;
    mGameState.coinCounter = 0;
    mGameState.enemies = nullptr;
    mGameState.enemyCounter = 0;
    mGameState.checkpoint = nullptr;
}

void Win::update(float deltaTime)
{
    (void) deltaTime;
}

void Win::render()
{
    DrawText("YOU WIN!", (int)mOrigin.x - 120, (int)mOrigin.y - 40, 55, WHITE);
    DrawText("All Levels Completed, Yay!!!", (int)mOrigin.x - 155, (int)mOrigin.y + 20, 28, WHITE);
    DrawText("Press ENTER to return to menu", (int)mOrigin.x - 210, (int)mOrigin.y + 70, 26, YELLOW);
}

void Win::shutdown()
{
    mGameState.player = nullptr;
    mGameState.map = nullptr;
    mGameState.coins = nullptr;
    mGameState.enemies = nullptr;
    mGameState.checkpoint = nullptr;
}