/**
* Author: Suha Hoque
* Assignment: Student’s Choice
* Date due: 2026-24-04, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "LevelC.h"

extern int gCoinsCollected;

LevelC::LevelC() : Scene{{0.0f}, "#87CEEB"} {}

LevelC::LevelC(Vector2 origin, const char *bgHexCode) : Scene{origin, bgHexCode} {}

LevelC::~LevelC() { shutdown(); }

void LevelC::initialise()
{
    mGameState.nextSceneID = -1;

    mGameState.coinSound = LoadSound("assets/audio/coin.mp3");
    mGameState.hitSound = LoadSound("assets/audio/hit.mp3");
    mGameState.checkpointSound = LoadSound("assets/audio/checkpoint.mp3");

    auto tileCenter = [&](int col, int row) -> Vector2
    {
        float left = mOrigin.x - (LEVEL_WIDTH * TILE_DIMENSION) / 2.0f;
        float top  = mOrigin.y - (LEVEL_HEIGHT * TILE_DIMENSION) / 2.0f;

        return {
            left + col * TILE_DIMENSION + TILE_DIMENSION / 2.0f,
            top  + row * TILE_DIMENSION + TILE_DIMENSION / 2.0f
        };
    };

    mGameState.map = new Map(
        LEVEL_WIDTH,
        LEVEL_HEIGHT,
        (unsigned int *) mLevelData,
        "assets/game/tileset.png",
        TILE_DIMENSION,
        14, 15,
        mOrigin
    );

    std::map<Direction, std::vector<int>> playerAnimationAtlas = {
        {UP,    { 0, 1, 2, 3, 4, 5, 6, 7, 8 }},
        {LEFT,  { 9, 10, 11, 12, 13, 14, 15, 16, 17 }},
        {DOWN,  { 18, 19, 20, 21, 22, 23, 24, 25, 26 }},
        {RIGHT, { 27, 28, 29, 30, 31, 32, 33, 34, 35 }}
    };

    mGameState.playerSpawn = tileCenter(1, 1);

    mGameState.player = new Entity(
        mGameState.playerSpawn,
        {80.0f, 80.0f},
        "assets/game/player.png",
        ATLAS,
        {4, 9},
        playerAnimationAtlas,
        PLAYER
    );

    mGameState.player->setSpeed(90.0f);
    mGameState.player->setColliderDimensions({26.0f, 62.0f});;
    mGameState.player->setColliderOffset({0.0f, 5.0f});
    mGameState.timeLimit = 180.0f;
    mGameState.timeRemaining = mGameState.timeLimit;

    mGameState.coinCounter = 5;
    mGameState.coins = new Entity[mGameState.coinCounter];

    mGameState.coins[0].setTexture("assets/game/coin.png");
    mGameState.coins[0].setEntityType(NPC);
    mGameState.coins[0].setScale({80.0f, 80.0f});
    mGameState.coins[0].setColliderDimensions({50.0f, 50.0f});

    mGameState.coins[1].setTexture("assets/game/coin.png");
    mGameState.coins[1].setEntityType(NPC);
    mGameState.coins[1].setScale({80.0f, 80.0f});
    mGameState.coins[1].setColliderDimensions({50.0f, 50.0f});

    mGameState.coins[2].setTexture("assets/game/coin.png");
    mGameState.coins[2].setEntityType(NPC);
    mGameState.coins[2].setScale({80.0f, 80.0f});
    mGameState.coins[2].setColliderDimensions({50.0f, 50.0f});

    mGameState.coins[3].setTexture("assets/game/coin.png");
    mGameState.coins[3].setEntityType(NPC);
    mGameState.coins[3].setScale({80.0f, 80.0f});
    mGameState.coins[3].setColliderDimensions({50.0f, 50.0f});

    mGameState.coins[4].setTexture("assets/game/coin.png");
    mGameState.coins[4].setEntityType(NPC);
    mGameState.coins[4].setScale({80.0f, 80.0f});
    mGameState.coins[4].setColliderDimensions({50.0f, 50.0f});

    mGameState.coins[0].setPosition(tileCenter(5, 10));
    mGameState.coins[1].setPosition(tileCenter(9, 10));
    mGameState.coins[2].setPosition(tileCenter(7, 3));
    mGameState.coins[3].setPosition(tileCenter(22, 10));
    mGameState.coins[4].setPosition(tileCenter(22, 1));

    mGameState.checkpoint = new Entity(
        tileCenter(22, 5),
        {75.0f, 95.0f},
        "assets/game/checkpoint.png",
        NPC
    );
    mGameState.checkpoint->setColliderDimensions({35.0f, 70.0f});

    mGameState.enemyCounter = 1;
    mGameState.enemies = new Entity[mGameState.enemyCounter];

    std::map<Direction, std::vector<int>> enemyAnimationAtlas = {
        {LEFT,  { 4, 5, 6, 7 }},
        {RIGHT, { 8, 9, 10, 11 }}
    };

    mGameState.enemies[0].setTexture("assets/game/ai3.png");
    mGameState.enemies[0].setTextureType(ATLAS);
    mGameState.enemies[0].setEntityType(NPC);
    mGameState.enemies[0].setScale({90.0f, 90.0f});
    mGameState.enemies[0].setColliderDimensions({35.0f, 60.0f});
    mGameState.enemies[0].setPosition(tileCenter(18, 9));

    mGameState.enemies[0].setSpriteSheetDimensions({4, 4});
    mGameState.enemies[0].setFrameSpeed(8);
    mGameState.enemies[0].setAnimationAtlas(enemyAnimationAtlas);
    mGameState.enemies[0].setDirection(LEFT);
    mGameState.enemies[0].setAIType(LERPER);
    mGameState.enemies[0].setAIState(IDLE);
    mGameState.enemies[0].setSpeed(45);
}

void LevelC::update(float deltaTime)
{   
    mGameState.timeRemaining -= GetFrameTime();
    if (mGameState.timeRemaining <= 0.0f)
    {
        mGameState.nextSceneID = LOSE;
        return;
    }

    mGameState.player->update(
        deltaTime,
        nullptr,
        mGameState.map,
        nullptr,
        0
    );

    for (int i = 0; i < mGameState.enemyCounter; i++)
    {
        mGameState.enemies[i].update(
            deltaTime,
            mGameState.player,
            mGameState.map,
            nullptr,
            0
        );
    }

    for (int i = 0; i < mGameState.coinCounter; i++)
    {
        if (mGameState.coins[i].isActive() &&
            mGameState.player->checkCollision(&mGameState.coins[i]))
        {
            mGameState.coins[i].deactivate();
            gCoinsCollected++;
            PlaySound(mGameState.coinSound);
        }
    }

    const float ATTACK_RANGE = 70.0f;
    for (int i = 0; i < mGameState.enemyCounter; i++)
    {
        if (!mGameState.enemies[i].isActive()) continue;

        float dist = Vector2Distance(
            mGameState.player->getPosition(),
            mGameState.enemies[i].getPosition()
        );

        if (dist <= ATTACK_RANGE &&
            mGameState.player->checkCollision(&mGameState.enemies[i]) &&
            mGameState.player->isAttacking())
        {
            PlaySound(mGameState.hitSound);
            mGameState.enemies[i].deactivate();
        }
    }

    bool allCoinsCollected = true;
    for (int i = 0; i < mGameState.coinCounter; i++)
    {
        if (mGameState.coins[i].isActive())
        {
            allCoinsCollected = false;
            break;
        }
    }

    bool allEnemiesDefeated = true;
    for (int i = 0; i < mGameState.enemyCounter; i++)
    {
        if (mGameState.enemies[i].isActive())
        {
            allEnemiesDefeated = false;
            break;
        }
    }

    if (mGameState.player->checkCollision(mGameState.checkpoint) &&
        allCoinsCollected && allEnemiesDefeated)
    {
        PlaySound(mGameState.checkpointSound);
        mGameState.nextSceneID = WIN;
    }
}

void LevelC::render()
{
    mGameState.map->render();

    for (int i = 0; i < mGameState.coinCounter; i++)
    {
        mGameState.coins[i].render();
    }

    for (int i = 0; i < mGameState.enemyCounter; i++)
    {
        mGameState.enemies[i].render();
    }

    if (mGameState.player->isAttacking())
    {
        const char* text = "ATTACKING ZOMBIE!";
        int textWidth = MeasureText(text, 28);
        Vector2 playerPos = mGameState.player->getPosition();

        DrawText(
            text,
            (int)(playerPos.x - textWidth / 2),
            (int)(playerPos.y - 80),
            28,
            RED
        );
    }

    mGameState.checkpoint->render();
    mGameState.player->render();
}

void LevelC::shutdown()
{
    UnloadSound(mGameState.coinSound);
    UnloadSound(mGameState.hitSound);
    UnloadSound(mGameState.checkpointSound);
    
    delete mGameState.player;
    delete[] mGameState.coins;
    delete[] mGameState.enemies;
    delete mGameState.checkpoint;
    delete mGameState.map;

    mGameState.player = nullptr;
    mGameState.coins = nullptr;
    mGameState.enemies = nullptr;
    mGameState.checkpoint = nullptr;
    mGameState.map = nullptr;
}