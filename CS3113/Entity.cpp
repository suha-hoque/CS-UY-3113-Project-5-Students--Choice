/**
* Author: Suha Hoque
* Assignment: Rise of the AI
* Date due: 2026-04-04, 11:59pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Entity.h"

Entity::Entity() : mPosition {0.0f, 0.0f}, mMovement {0.0f, 0.0f}, 
                   mVelocity {0.0f, 0.0f}, mAcceleration {0.0f, 0.0f},
                   mScale {DEFAULT_SIZE, DEFAULT_SIZE},
                   mColliderDimensions {DEFAULT_SIZE, DEFAULT_SIZE},
                   mColliderOffset {0.0f, 0.0f}, 
                   mTexture {NULL}, mTextureType {SINGLE}, mAngle {0.0f},
                   mSpriteSheetDimensions {}, mDirection {RIGHT}, 
                   mAnimationAtlas {{}}, mAnimationIndices {}, mFrameSpeed {0},
                   mEntityType {NONE} { }

Entity::Entity(Vector2 position, Vector2 scale, const char *textureFilepath, 
    EntityType entityType) : mPosition {position}, mVelocity {0.0f, 0.0f}, 
    mAcceleration {0.0f, 0.0f}, mScale {scale}, mMovement {0.0f, 0.0f}, 
    mColliderDimensions {scale}, mColliderOffset {0.0f, 0.0f},
    mTexture {LoadTexture(textureFilepath)}, 
    mTextureType {SINGLE}, mDirection {RIGHT}, mAnimationAtlas {{}}, 
    mAnimationIndices {}, mFrameSpeed {0}, mSpeed {DEFAULT_SPEED}, 
    mAngle {0.0f}, mEntityType {entityType} { }

Entity::Entity(Vector2 position, Vector2 scale, const char *textureFilepath, 
        TextureType textureType, Vector2 spriteSheetDimensions, std::map<Direction, 
        std::vector<int>> animationAtlas, EntityType entityType) : 
        mPosition {position}, mVelocity {0.0f, 0.0f}, 
        mAcceleration {0.0f, 0.0f}, mMovement { 0.0f, 0.0f }, mScale {scale},
        mColliderDimensions {scale}, mColliderOffset {0.0f, 0.0f},
        mTexture {LoadTexture(textureFilepath)}, 
        mTextureType {ATLAS}, mSpriteSheetDimensions {spriteSheetDimensions},
        mAnimationAtlas {animationAtlas}, mDirection {RIGHT},
        mAnimationIndices {animationAtlas.at(RIGHT)}, 
        mFrameSpeed {DEFAULT_FRAME_SPEED}, mAngle { 0.0f }, 
        mSpeed { DEFAULT_SPEED }, mEntityType {entityType} { }

Entity::~Entity() { UnloadTexture(mTexture); };

void Entity::checkCollisionY(Entity *collidableEntities, int collisionCheckCount)
{
    for (int i = 0; i < collisionCheckCount; i++)
    {
        // STEP 1: For every entity that our player can collide with...
        Entity *collidableEntity = &collidableEntities[i];
        
        if (isColliding(collidableEntity))
        {
            // STEP 2: Calculate the distance between its centre and our centre
            //         and use that to calculate the amount of overlap between
            //         both bodies.
            float yDistance = fabs(mPosition.y - collidableEntity->mPosition.y);
            float yOverlap  = fabs(yDistance - (mColliderDimensions.y / 2.0f) - 
                              (collidableEntity->mColliderDimensions.y / 2.0f));
            
            // STEP 3: "Unclip" ourselves from the other entity, and zero our
            //         vertical velocity.
            if (mVelocity.y > 0) 
            {
                mPosition.y -= yOverlap;
                mVelocity.y  = 0;
                mIsCollidingBottom = true;
            } else if (mVelocity.y < 0) 
            {
                mPosition.y += yOverlap;
                mVelocity.y  = 0;
                mIsCollidingTop = true;

                if (collidableEntity->mEntityType == BLOCK)
                    collidableEntity->deactivate();
            }
        }
    }
}

void Entity::checkCollisionX(Entity *collidableEntities, int collisionCheckCount)
{
    for (int i = 0; i < collisionCheckCount; i++)
    {
        Entity *collidableEntity = &collidableEntities[i];
        
        if (isColliding(collidableEntity))
        {            
            // When standing on a platform, we're always slightly overlapping
            // it vertically due to gravity, which causes false horizontal
            // collision detections. So the solution I found is only resolve X
            // collisions if there's significant Y overlap, preventing the 
            // platform we're standing on from acting like a wall.
            float yDistance = fabs(mPosition.y - collidableEntity->mPosition.y);
            float yOverlap  = fabs(yDistance - (mColliderDimensions.y / 2.0f) - (collidableEntity->mColliderDimensions.y / 2.0f));

            // Skip if barely touching vertically (standing on platform)
            if (yOverlap < Y_COLLISION_THRESHOLD) continue;

            float xDistance = fabs(mPosition.x - collidableEntity->mPosition.x);
            float xOverlap  = fabs(xDistance - (mColliderDimensions.x / 2.0f) - (collidableEntity->mColliderDimensions.x / 2.0f));

            if (mVelocity.x > 0) {
                mPosition.x     -= xOverlap;
                mVelocity.x      = 0;

                // Collision!
                mIsCollidingRight = true;
            } else if (mVelocity.x < 0) {
                mPosition.x    += xOverlap;
                mVelocity.x     = 0;
 
                // Collision!
                mIsCollidingLeft = true;
            }
        }
    }
}

void Entity::checkCollisionY(Map *map)
{
    float xOverlap, yOverlap;

    float halfWidth  = mColliderDimensions.x / 2.0f;
    float halfHeight = mColliderDimensions.y / 2.0f;

    Vector2 probeLeft, probeRight;

    if (mVelocity.y > 0)
    {
        probeLeft = {
            mPosition.x + mColliderOffset.x - halfWidth + 5.0f,
            mPosition.y + mColliderOffset.y + halfHeight
        };

        probeRight = {
            mPosition.x + mColliderOffset.x + halfWidth - 5.0f,
            mPosition.y + mColliderOffset.y + halfHeight
        };

        if (map->isSolidTileAt(probeLeft, &xOverlap, &yOverlap) ||
            map->isSolidTileAt(probeRight, &xOverlap, &yOverlap))
        {
            mPosition.y -= yOverlap;
            mVelocity.y = 0;
            mIsCollidingBottom = true;
        }
    }
    else if (mVelocity.y < 0)
    {
        probeLeft = {
            mPosition.x + mColliderOffset.x - halfWidth + 5.0f,
            mPosition.y + mColliderOffset.y - halfHeight
        };

        probeRight = {
            mPosition.x + mColliderOffset.x + halfWidth - 5.0f,
            mPosition.y + mColliderOffset.y - halfHeight
        };

        if (map->isSolidTileAt(probeLeft, &xOverlap, &yOverlap) ||
            map->isSolidTileAt(probeRight, &xOverlap, &yOverlap))
        {
            mPosition.y += yOverlap;
            mVelocity.y = 0;
            mIsCollidingTop = true;
        }
    }
}

void Entity::checkCollisionX(Map *map)
{
    float xOverlap, yOverlap;

    float halfWidth  = mColliderDimensions.x / 2.0f;
    float halfHeight = mColliderDimensions.y / 2.0f;

    Vector2 probeTop, probeBottom;

    if (mVelocity.x > 0)
    {
        probeTop = {
            mPosition.x + mColliderOffset.x + halfWidth,
            mPosition.y + mColliderOffset.y - halfHeight + 5.0f
        };

        probeBottom = {
            mPosition.x + mColliderOffset.x + halfWidth,
            mPosition.y + mColliderOffset.y + halfHeight - 5.0f
        };

        if (map->isSolidTileAt(probeTop, &xOverlap, &yOverlap) ||
            map->isSolidTileAt(probeBottom, &xOverlap, &yOverlap))
        {
            mPosition.x -= xOverlap;
            mVelocity.x = 0;
            mIsCollidingRight = true;
        }
    }
    else if (mVelocity.x < 0)
    {
        probeTop = {
            mPosition.x + mColliderOffset.x - halfWidth,
            mPosition.y + mColliderOffset.y - halfHeight + 5.0f
        };

        probeBottom = {
            mPosition.x + mColliderOffset.x - halfWidth,
            mPosition.y + mColliderOffset.y + halfHeight - 5.0f
        };

        if (map->isSolidTileAt(probeTop, &xOverlap, &yOverlap) ||
            map->isSolidTileAt(probeBottom, &xOverlap, &yOverlap))
        {
            mPosition.x += xOverlap;
            mVelocity.x = 0;
            mIsCollidingLeft = true;
        }
    }
}

bool Entity::isColliding(Entity *other) const 
{
    float thisCenterX  = mPosition.x + mColliderOffset.x;
    float thisCenterY  = mPosition.y + mColliderOffset.y;
    float otherCenterX = other->getPosition().x + other->getColliderOffset().x;
    float otherCenterY = other->getPosition().y + other->getColliderOffset().y;

    float xDistance = fabs(thisCenterX - otherCenterX) -
        ((mColliderDimensions.x + other->getColliderDimensions().x) / 2.0f);
    float yDistance = fabs(thisCenterY - otherCenterY) -
        ((mColliderDimensions.y + other->getColliderDimensions().y) / 2.0f);

    if (xDistance < 0.0f && yDistance < 0.0f) return true;

    return false;
}

void Entity::animate(float deltaTime)
{
    mAnimationIndices = mAnimationAtlas.at(mDirection);

    mAnimationTime += deltaTime;
    float framesPerSecond = 1.0f / mFrameSpeed;

    if (mAnimationTime >= framesPerSecond)
    {
        mAnimationTime = 0.0f;

        mCurrentFrameIndex++;
        mCurrentFrameIndex %= mAnimationIndices.size();
    }
}

void Entity::AIWander() { moveLeft(); }

void Entity::AIFollow(Entity *target)
{
    switch (mAIState)
    {
    case IDLE:
        if (Vector2Distance(mPosition, target->getPosition()) < 250.0f) 
            mAIState = WALKING;
        break;

    case WALKING:
        if (mPosition.x > target->getPosition().x) moveLeft();
        else moveRight();
    
    default:
        break;
    }
}

void Entity::AILerp(Entity *target, float deltaTime)
{
    switch (mAIState)
    {
    case IDLE:
        if (Vector2Distance(mPosition, target->getPosition()) < 350.0f)
            mAIState = FOLLOWING;
        break;

    case FOLLOWING:
    {
        Vector2 targetPos = target->getPosition();
        float t = mLerpFactor * deltaTime;

        mPosition.x = mPosition.x + (targetPos.x - mPosition.x) * t;
        mPosition.y = mPosition.y + (targetPos.y - mPosition.y) * t;

        if (mPosition.x > targetPos.x) setDirection(LEFT);
        else setDirection(RIGHT);
        break;
    }

    default:
        break;
    }
}

void Entity::AIActivate(Entity *target, float deltaTime)
{
    switch (mAIType)
    {
    case WANDERER:
        AIWander();
        break;

    case FOLLOWER:
        AIFollow(target);
        break;

    case LERPER:
        AILerp(target, deltaTime);
        break;
    
    default:
        break;
    }
}

void Entity::update(float deltaTime, Entity *player, Map *map, 
    Entity *collidableEntities, int collisionCheckCount)
{
     if (mEntityStatus == INACTIVE) return;

    if (mEntityType == NPC) AIActivate(player, deltaTime);

    resetColliderFlags();

    mVelocity.x = mMovement.x * mSpeed;
    mVelocity.y = mMovement.y * mSpeed;

    mPosition.y += mVelocity.y * deltaTime;
    checkCollisionY(collidableEntities, collisionCheckCount);
    checkCollisionY(map);

    mPosition.x += mVelocity.x * deltaTime;
    checkCollisionX(collidableEntities, collisionCheckCount);
    checkCollisionX(map);

    if (mTextureType == ATLAS && GetLength(mMovement) != 0)
        animate(deltaTime);

}

void Entity::render()
{
    if(mEntityStatus == INACTIVE) return;

    Rectangle textureArea;

    switch (mTextureType)
    {
        case SINGLE:
            // Whole texture (UV coordinates)
            textureArea = {
                // top-left corner
                0.0f, 0.0f,

                // bottom-right corner (of texture)
                static_cast<float>(mTexture.width),
                static_cast<float>(mTexture.height)
            };
            break;
        case ATLAS:
            textureArea = getUVRectangle(
                &mTexture, 
                mAnimationIndices[mCurrentFrameIndex], 
                mSpriteSheetDimensions.x, 
                mSpriteSheetDimensions.y
            );
        
        default: break;
    }

    // Destination rectangle – centred on gPosition
    Rectangle destinationArea = {
        mPosition.x,
        mPosition.y,
        static_cast<float>(mScale.x),
        static_cast<float>(mScale.y)
    };

    // Origin inside the source texture (centre of the texture)
    Vector2 originOffset = {
        static_cast<float>(mScale.x) / 2.0f,
        static_cast<float>(mScale.y) / 2.0f
    };

    // Render the texture on screen
    DrawTexturePro(
        mTexture, 
        textureArea, destinationArea, originOffset,
        mAngle, WHITE
    );

    // displayCollider();
}

void Entity::displayCollider() 
{
    // draw the collision box
    Rectangle colliderBox = {
        mPosition.x + mColliderOffset.x - mColliderDimensions.x / 2.0f,
        mPosition.y + mColliderOffset.y - mColliderDimensions.y / 2.0f,
        mColliderDimensions.x,
        mColliderDimensions.y                       
    };

    DrawRectangleLines(
        colliderBox.x,      // Top-left X
        colliderBox.y,      // Top-left Y
        colliderBox.width,  // Width
        colliderBox.height, // Height
        GREEN               // Color
    );
}