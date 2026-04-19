#include "Scene.h"

#ifndef LEVELB_H
#define LEVELB_H


class LevelB : public Scene {
private:
    unsigned int mLevelData[LEVEL_WIDTH * LEVEL_HEIGHT] = {
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    2,0,0,0,0,0,2,0,0,0,0,0,2,0,0,0,2,0,0,0,0,0,0,2,
    2,0,2,2,2,0,2,0,2,2,2,0,2,0,2,0,2,0,2,2,2,2,0,2,
    2,0,2,0,0,0,0,0,2,0,0,0,2,0,2,0,0,0,2,0,0,2,0,2,
    2,0,2,0,2,2,2,0,2,0,2,2,2,2,2,2,2,0,2,0,2,2,0,2,
    2,0,2,0,0,0,0,0,2,0,0,0,0,0,0,0,2,0,2,0,0,0,0,2,
    2,0,2,2,2,2,2,0,2,2,2,2,2,2,2,2,2,0,2,2,2,2,0,2,
    2,0,0,0,0,0,2,0,0,0,0,0,2,0,0,0,2,0,0,0,0,2,0,2,
    2,2,2,2,2,0,2,2,2,2,2,0,2,0,2,0,2,2,2,2,0,2,0,2,
    2,0,0,0,0,0,0,0,0,0,2,0,0,0,2,0,0,0,0,2,0,2,0,2,
    2,0,2,0,2,2,2,2,2,0,2,2,2,2,2,0,2,2,0,0,0,0,0,2,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2
};

public:
    static constexpr float TILE_DIMENSION = 64.0f;

    LevelB();
    LevelB(Vector2 origin, const char *bgHexCode);
    ~LevelB();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif