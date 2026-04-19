/**
* Author: Suha Hoque
* Assignment: Student’s Choice
* Date due: 2026-24-04, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "CS3113/Entity.h"
#include "CS3113/Scene.h"
#include "CS3113/cs3113.h"
#include "CS3113/LevelA.h"
#include "CS3113/LevelB.h"
#include "CS3113/LevelC.h"
#include "CS3113/Menu.h"
#include "CS3113/Win.h"
#include "CS3113/Lose.h"
#include "CS3113/ShaderProgram.h"
#include "CS3113/Effects.h"
#include <cmath>


constexpr int SCREEN_WIDTH = 1000,
              SCREEN_HEIGHT = 600,
              FPS = 120;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };
constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

float gTime = 0.0f;

int gCoinsCollected = 0;

AppStatus gAppStatus = RUNNING;
float gPreviousTicks = 0.0f,
      gTimeAccumulator = 0.0f;

Camera2D gCamera = { 0 };

Scene *gCurrentScene = nullptr;
std::vector<Scene*> gLevels = {};

Menu *gMenu = nullptr;
LevelA *gLevelA = nullptr;
LevelB *gLevelB = nullptr;
LevelC *gLevelC = nullptr;
Win *gWin = nullptr;
Lose *gLose = nullptr;
Effects *gEffects = nullptr;

Music gBGM;

ShaderProgram gShader;
Vector2 gLightPosition = { 0.0f, 0.0f };


void switchScene(Scene *scene);
void initialise();
void processInput();
void update();
void render();
void shutdown();


void switchScene(Scene *scene)
{
    gCurrentScene = scene;
    gCurrentScene->initialise();

    if (scene == gLevels[LEVEL_A] || scene == gLevels[LEVEL_B] || scene == gLevels[LEVEL_C])
    {
        gCoinsCollected = 0;
    }

    if (gCurrentScene->getState().player != nullptr)
        gCamera.target = gCurrentScene->getState().player->getPosition();
    else
        gCamera.target = ORIGIN;

    if (gEffects != nullptr)
    {
        gEffects->start(FADEIN);
    }    
}


void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Rise of the AI");
    InitAudioDevice();
    gBGM = LoadMusicStream("assets/audio/bgm.mp3");
    PlayMusicStream(gBGM);
    SetMusicVolume(gBGM, 0.5f);

    gEffects = new Effects(ORIGIN, (float)SCREEN_WIDTH * 1.5f, (float)SCREEN_HEIGHT * 1.5f);
    gEffects->start(FADEIN);
    gShader.load("shaders/vertex.glsl", "shaders/fragment.glsl");

    gMenu = new Menu(ORIGIN, "#000000");
    gLevelA = new LevelA(ORIGIN, "#87CEEB");
    gLevelB = new LevelB(ORIGIN, "#87CEEB");
    gLevelC = new LevelC(ORIGIN, "#87CEEB");
    gWin = new Win(ORIGIN, "#00FF00");
    gLose = new Lose(ORIGIN, "#FF0000");

    gLevels.push_back(gMenu);
    gLevels.push_back(gLevelA);
    gLevels.push_back(gLevelB);
    gLevels.push_back(gLevelC);
    gLevels.push_back(gWin);
    gLevels.push_back(gLose);

    switchScene(gLevels[MENU]);

    gCamera.offset = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom = 1.5f;

    SetTargetFPS(FPS);
}


void processInput()
{
    if (gCurrentScene == gLevels[LEVEL_A] ||
        gCurrentScene == gLevels[LEVEL_B] ||
        gCurrentScene == gLevels[LEVEL_C])
    {
        gCurrentScene->getState().player->resetMovement();

        if (IsKeyDown(KEY_A)) gCurrentScene->getState().player->moveLeft();
        if (IsKeyDown(KEY_D)) gCurrentScene->getState().player->moveRight();
        if (IsKeyDown(KEY_W)) gCurrentScene->getState().player->moveUp();
        if (IsKeyDown(KEY_S)) gCurrentScene->getState().player->moveDown();

        if (GetLength(gCurrentScene->getState().player->getMovement()) > 1.0f)
            gCurrentScene->getState().player->normaliseMovement();

        bool closeToEnemy = false;

        for (int i = 0; i < gCurrentScene->getState().enemyCounter; i++)
        {
            Entity &enemy = gCurrentScene->getState().enemies[i];

            if (!enemy.isActive()) continue;

            float dist = Vector2Distance(
                gCurrentScene->getState().player->getPosition(),
                enemy.getPosition()
            );

            if (dist <= 70.0f)
            {
                closeToEnemy = true;
                break;
            }
        }

        gCurrentScene->getState().player->setAttacking(
            closeToEnemy && IsKeyDown(KEY_SPACE)
        );
    }

    if (gCurrentScene == gLevels[MENU] && IsKeyPressed(KEY_ENTER))
    {
        gCoinsCollected = 0;
        switchScene(gLevels[LEVEL_A]);
    }

    if (gCurrentScene == gLevels[WIN] && IsKeyPressed(KEY_ENTER))
    {
        gCoinsCollected = 0;
        switchScene(gLevels[MENU]);
    }

    if (gCurrentScene == gLevels[LOSE] && IsKeyPressed(KEY_ENTER))
    {
        gCoinsCollected = 0;
        switchScene(gLevels[MENU]);
    }

    if (IsKeyPressed(KEY_ONE)) switchScene(gLevels[LEVEL_A]);
    if (IsKeyPressed(KEY_TWO)) switchScene(gLevels[LEVEL_B]);
    if (IsKeyPressed(KEY_THREE)) switchScene(gLevels[LEVEL_C]);
    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
}



void update()
{
    UpdateMusicStream(gBGM);

    float pitch = 1.0f;

    if (gCurrentScene == gLevels[LEVEL_B])
    {
        pitch = 1.15f;
    }
    else if (gCurrentScene == gLevels[LEVEL_C])
    {
        pitch = 1.3f;
    }

    SetMusicPitch(gBGM, pitch);

    float ticks = (float) GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks = ticks;
    deltaTime += gTimeAccumulator;
    gTime += GetFrameTime();

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        gCurrentScene->update(FIXED_TIMESTEP);
        deltaTime -= FIXED_TIMESTEP;

        if (gCurrentScene->getState().player != nullptr)
            {
                Vector2 currentPlayerPosition = gCurrentScene->getState().player->getPosition();
                panCamera(&gCamera, &currentPlayerPosition);
                gLightPosition = gCurrentScene->getState().player->getPosition();
            }

        Vector2 viewOffset = gCamera.target;
        if (gEffects != nullptr)
        {
            gEffects->update(FIXED_TIMESTEP, &viewOffset);
        }    
    }

    if (gCurrentScene->getState().nextSceneID != -1)
    {
        int id = gCurrentScene->getState().nextSceneID;
        switchScene(gLevels[id]);
    }
}

void render()
{
    BeginDrawing();
    ClearBackground(BLACK);

    BeginMode2D(gCamera);

    bool isGameplayScene =
        gCurrentScene == gLevels[LEVEL_A] ||
        gCurrentScene == gLevels[LEVEL_B] ||
        gCurrentScene == gLevels[LEVEL_C];

    if (isGameplayScene)
    {
        gShader.begin();
        gShader.setVector2("lightPosition", gLightPosition);
        gShader.setFloat("time", gTime);
        gCurrentScene->render();
        gShader.end();
    }
    else
    {
        gCurrentScene->render();
    }

    if (gEffects != nullptr)
    {
        gEffects->render();
    }

    EndMode2D();

    if (isGameplayScene)
    {
        int totalCoinsForLevel = gCurrentScene->getState().coinCounter;
        int timeLeft = (int)ceil(gCurrentScene->getState().timeRemaining);

        const char* levelTitle = "";
        if (gCurrentScene == gLevels[LEVEL_A]) levelTitle = "Level 1";
        else if (gCurrentScene == gLevels[LEVEL_B]) levelTitle = "Level 2";
        else if (gCurrentScene == gLevels[LEVEL_C]) levelTitle = "Level 3";

        DrawText(levelTitle, 20, 20, 28, WHITE);

        DrawText(TextFormat("Coins Collected: %d/%d", gCoinsCollected, totalCoinsForLevel),
                 20, 55, 28, YELLOW);
        
        DrawText(TextFormat("Time: %d secs left", timeLeft),
                 20, 90, 28, WHITE);
    }

    EndDrawing();
}

void shutdown()
{
    delete gMenu;
    delete gLevelA;
    delete gLevelB;
    delete gLevelC;
    delete gWin;
    delete gLose;
    delete gEffects;
    gEffects = nullptr;

    for (int i = 0; i < (int) gLevels.size(); i++) gLevels[i] = nullptr;
    gLevels.clear();

    gShader.unload();
    StopMusicStream(gBGM);
    UnloadMusicStream(gBGM);

    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        render();
    }

    shutdown();
    return 0;
}