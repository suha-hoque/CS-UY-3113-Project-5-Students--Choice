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
#include "Menu.h"

extern int gCoinsCollected;

Menu::Menu() : Scene{{0.0f}, "#000000"} {}

Menu::Menu(Vector2 origin, const char *bgHexCode) : Scene{origin, bgHexCode} {}

Menu::~Menu() { shutdown(); }

void Menu::initialise()
{
    mGameState.nextSceneID = -1;
    mGameState.player = nullptr;
    mGameState.map = nullptr;
    mGameState.coins = nullptr;
    mGameState.coinCounter = 0;
    mGameState.enemies = nullptr;
    mGameState.enemyCounter = 0;
    mGameState.checkpoint = nullptr;

    gCoinsCollected = 0;
}

void Menu::update(float deltaTime)
{
    (void) deltaTime;
}

void Menu::render()
{
    DrawText("Escape the Maze", (int)mOrigin.x - 220, (int)mOrigin.y - 120, 50, WHITE);
    DrawText("Press ENTER to Start", (int)mOrigin.x - 175, (int)mOrigin.y - 50, 30, YELLOW);
    DrawText("Use WASD to move", (int)mOrigin.x - 110, (int)mOrigin.y + 10, 26, LIGHTGRAY);
    DrawText("Collect all coins, defeat the zombie,", (int)mOrigin.x - 210, (int)mOrigin.y + 55, 24, LIGHTGRAY);
    DrawText("and reach the checkpoint.", (int)mOrigin.x - 155, (int)mOrigin.y + 90, 24, LIGHTGRAY);
    DrawText("Use SPACE to attack!", (int)mOrigin.x - 150, (int)mOrigin.y + 135, 24, LIGHTGRAY);
}

void Menu::shutdown()
{
    mGameState.player = nullptr;
    mGameState.map = nullptr;
    mGameState.coins = nullptr;
    mGameState.enemies = nullptr;
    mGameState.checkpoint = nullptr;
}