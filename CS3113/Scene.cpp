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

Scene::Scene() : mOrigin{{}}
{
    mGameState.player = nullptr;
    mGameState.map = nullptr;
    mGameState.coins = nullptr;
    mGameState.coinCounter = 0;
    mGameState.enemies = nullptr;
    mGameState.enemyCounter = 0;
    mGameState.checkpoint = nullptr;
    mGameState.nextSceneID = -1;
    mGameState.timeLimit = 0.0f;
    mGameState.timeRemaining = 0.0f;

    mGameState.bgm = { 0 };
    mGameState.coinSound = { 0 };
    mGameState.hitSound = { 0 };
    mGameState.checkpointSound = { 0 };
}

Scene::Scene(Vector2 origin, const char *bgHexCode)
    : mOrigin{origin}, mBGColourHexCode{bgHexCode}
{
    mGameState.player = nullptr;
    mGameState.map = nullptr;
    mGameState.coins = nullptr;
    mGameState.coinCounter = 0;
    mGameState.enemies = nullptr;
    mGameState.enemyCounter = 0;
    mGameState.checkpoint = nullptr;
    mGameState.nextSceneID = -1;

    mGameState.bgm = { 0 };
    mGameState.coinSound = { 0 };
    mGameState.hitSound = { 0 };
    mGameState.checkpointSound = { 0 };
}