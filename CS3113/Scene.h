#include "Entity.h"

#ifndef SCENE_H
#define SCENE_H

enum Scenes {
    MENU = 0,
    LEVEL_A,
    LEVEL_B,
    LEVEL_C,
    WIN,
    LOSE
};

constexpr int LEVEL_WIDTH  = 24;
constexpr int LEVEL_HEIGHT = 12;

struct GameState
{
    Entity *player;
    Map *map;

    Entity *coins;
    int coinCounter;

    Entity *enemies;
    int enemyCounter;

    Entity *checkpoint;
    Vector2 playerSpawn;

    Music bgm;
    Sound coinSound;
    Sound hitSound;
    Sound checkpointSound;

    int nextSceneID;

    float timeLimit;
    float timeRemaining;
};

class Scene
{
protected:
    GameState mGameState;
    Vector2 mOrigin;
    const char *mBGColourHexCode = "#000000";

public:
    Scene();
    Scene(Vector2 origin, const char *bgHexCode);

    virtual void initialise() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void shutdown() = 0;

    GameState getState() const { return mGameState; }
    Vector2 getOrigin() const { return mOrigin;    }
    const char* getBGColourHexCode() const { return mBGColourHexCode; }
};

#endif
