/**
* Author: Suha Hoque
* Assignment: Student’s Choice
* Date due: 2026-24-04, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Map.h"

Map::Map(int mapColumns, int mapRows, unsigned int *levelData,
         const char *textureFilePath, float tileSize, int textureColumns,
         int textureRows, Vector2 origin) : 
         mMapColumns {mapColumns}, mMapRows {mapRows}, 
         mTextureAtlas { LoadTexture(textureFilePath) },
         mLevelData {levelData }, mTileSize {tileSize}, 
         mTextureColumns {textureColumns}, mTextureRows {textureRows},
         mOrigin {origin} { build(); }

Map::~Map() { UnloadTexture(mTextureAtlas); }

void Map::build()
{
    // Calculate map boundaries in world coordinates
    mLeftBoundary   = mOrigin.x - (mMapColumns * mTileSize) / 2.0f;
    mRightBoundary  = mOrigin.x + (mMapColumns * mTileSize) / 2.0f;
    mTopBoundary    = mOrigin.y - (mMapRows * mTileSize) / 2.0f;
    mBottomBoundary = mOrigin.y + (mMapRows * mTileSize) / 2.0f;

    // Precompute texture areas for each tile
    for (int row = 0; row < mTextureRows; row++)
    {
        for (int col = 0; col < mTextureColumns; col++)
        {
            Rectangle textureArea = {
                (float) col * (mTextureAtlas.width / mTextureColumns),
                (float) row * (mTextureAtlas.height / mTextureRows),
                (float) mTextureAtlas.width / mTextureColumns,
                (float) mTextureAtlas.height / mTextureRows
            };

            mTextureAreas.push_back(textureArea);
        }
    }
}

void Map::render()
{
    constexpr int GRASS_TILE_INDEX = 5; // walking path
    constexpr int WALL_TILE_INDEX  = 0; // wall

    for (int row = 0; row < mMapRows; row++)
    {
        for (int col = 0; col < mMapColumns; col++)
        {
            int tileValue = mLevelData[row * mMapColumns + col];

            int atlasIndex = GRASS_TILE_INDEX;
            if (tileValue == 2)
            {
                atlasIndex = WALL_TILE_INDEX;
            }

            Rectangle source = mTextureAreas[atlasIndex];

            Rectangle dest = {
                mLeftBoundary + col * mTileSize + mTileSize / 2.0f,
                mTopBoundary + row * mTileSize + mTileSize / 2.0f,
                mTileSize,
                mTileSize
            };

            DrawTexturePro(
                mTextureAtlas,
                source,
                dest,
                { mTileSize / 2.0f, mTileSize / 2.0f },
                0.0f,
                WHITE
            );
        }
    }
}

bool Map::isSolidTileAt(Vector2 position, float *xOverlap, float *yOverlap)
{
    int tileXIndex = (int)((position.x - mLeftBoundary) / mTileSize);
    int tileYIndex = (int)((position.y - mTopBoundary) / mTileSize);

    if (tileXIndex < 0 || tileXIndex >= mMapColumns ||
        tileYIndex < 0 || tileYIndex >= mMapRows)
    {
        return false;
    }

    int tile = mLevelData[tileYIndex * mMapColumns + tileXIndex];

    if (tile != 2) return false;

    float tileCenterX = mLeftBoundary + tileXIndex * mTileSize + mTileSize / 2.0f;
    float tileCenterY = mTopBoundary + tileYIndex * mTileSize + mTileSize / 2.0f;

    float xDistance = fabs(position.x - tileCenterX);
    float yDistance = fabs(position.y - tileCenterY);

    *xOverlap = (mTileSize / 2.0f) - xDistance;
    *yOverlap = (mTileSize / 2.0f) - yDistance;

    return true;
}