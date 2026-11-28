//---------------------------------------------------------
// file:	game.c
// author:	Team 4567
// email:	na
//
// brief:	na
//
// Copyright © 2026 DigiPen, All rights reserved.
//---------------------------------------------------------
#include <stdio.h>
#include "game.h"
#include "utils.h"
#include "cprocessing.h"
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>
#include "levels.h"
#include "mainMenu.h"
#include "settings.h"

Player player;
CP_Font gameFont;
CP_Image crosshair, darkCursor, heartIcon;
CP_Sound buttonSFX, finishSFX;
CP_Sound levelMusic = NULL;
float spawnTimer;
#define MAX_CIRCLES 10
#define CIRCLE_CATEGORY_COUNT 4
#define HUD_HEIGHT 90.0f
#define SHRINK_START_RATIO 0.3f 
#define MIN_SHRINK_SCALE   0.5f

#define POINT_DRAIN_INTERVAL 1.0f  
#define POINT_DRAIN_AMOUNT   1

#define INTRO_DURATION 5.0f
static float introTimer = 0.0f;

static float pointDrainTimer = 0.0f;

//the counters for the combo featre
#define COMBO_STEP       5
#define COMBO_MULT_STEP  0.5f
#define COMBO_MAX_MULT   3.0f
#define COMBO_WINDOW     2.5f

#define UNLIMITED_TIME_BONUS 15.0f
#define UNLIMITED_MAX_TIME 120.0f

static int unlimitedStage = 1;
int playFinish = 0;

/* Level difficulty settings */
static float circleScale = 1.5f;
static float circleMinSpeed = 100.0f;
static float circleMaxSpeed = 200.0f;
static float spawnInterval = 1.0f;
static int targetScore = 300;
static float levelTimeLimit = 60.0f;
static GameStatus gameStatus = GAME_PLAYING;
static float tScaler = 1.0f;
static float timeChanger = 3.0f;
static int   comboCount = 0;
static float comboTimer = 0.0f;
static float frameTimer = 0.0f;

static float multiplier = 1.0f;

float circleVelX[MAX_CIRCLES];
float circleVelY[MAX_CIRCLES];
static float circleBaseRadius[MAX_CIRCLES];
static float circleMaxLife[MAX_CIRCLES];
static float effectTimer[CIRCLE_TYPE_COUNT];
float effectTimerMax[CIRCLE_TYPE_COUNT];
float duration;
float mouseX, mouseY;
static int circleFrame = 0;
static int frameTotal = 3;
static int circleColour = 0;
static int pauseInSettings = 0;

CP_Image crosshair;
CP_Image circleImages[3][CIRCLE_CATEGORY_COUNT];
CP_Sound circleSounds[CIRCLE_CATEGORY_COUNT];
CircleTarget circles[MAX_CIRCLES];

/* Circle types */
static const CircleType penaltyTypes[] = {
    CIRCLE_LOSE_POINTS,
    CIRCLE_LOSE_HEART,
    CIRCLE_LOSE_TIME
};

static const CircleType bonusTypes[] = {
    //CIRCLE_TIME_BUFF,
    CIRCLE_DOUBLE_POINTS
    //CIRCLE_EXTRA_HEART
};

static const CircleType debuffTypes[] = {
    CIRCLE_DARKNESS,
    CIRCLE_INVERTED_MOUSE,
    CIRCLE_LESS_POINTS,
    CIRCLE_COLOURBLIND
};

static float GetComboMultiplier(void)
{
    float m = 1.0f + (comboCount / COMBO_STEP) * COMBO_MULT_STEP;
    return (m > COMBO_MAX_MULT) ? COMBO_MAX_MULT : m;
}

static void UpdateCombo(float dt)
{
    if (comboCount > 0)
    {
        comboTimer -= dt;
        if (comboTimer <= 0.0f)
        {
            comboCount = 0;
            comboTimer = 0.0f;
        }
    }
}

//check effect duration
static int IsEffectActive(CircleType type)
{
    return effectTimer[type] > 0.0f;
}

//start the effect time
static void StartEffect(CircleType type)
{
    duration = (float)(rand() % 3 + 3);
    if (IsEffectActive(CIRCLE_LOSE_HEART) || IsEffectActive(CIRCLE_LOSE_TIME) || IsEffectActive(CIRCLE_LOSE_POINTS))
    {
        effectTimer[type] = 1.5f;
    }
    else {
            effectTimer[type] += duration;
            effectTimerMax[type] = effectTimer[type];
        };
}

//update time each time
static void UpdateEffects(float dt)
{
    for (int i = 0; i < CIRCLE_TYPE_COUNT; i++)
    {
        if (effectTimer[i] > 0.0f)
        {
            effectTimer[i] -= dt;

            if (effectTimer[i] < 0.0f)
            {
                effectTimer[i] = 0.0f;
            }
        }
    }
}

//not finished yet (buffs + debuffs req)

static void ApplyCircleEffect(CircleTarget* circle)
{
    switch (circle->type)
    {
    case CIRCLE_NORMAL:
    {
        multiplier =  GetComboMultiplier();

        if (IsEffectActive(CIRCLE_DOUBLE_POINTS))
        {
            multiplier *= 2.0f;
        }

        if (IsEffectActive(CIRCLE_LESS_POINTS))
        {
            multiplier *= 0.5f;
        }

        player.points += (int)(circle->pointValue * multiplier);
        break;
    }
    /*
    CIRCLE_TIME_BUFF,
CIRCLE_DOUBLE_POINTS,
CIRCLE_EXTRA_HEART
*/
    case CIRCLE_TIME_BUFF:
        player.timeRemaining += timeChanger;
        break;

    case CIRCLE_EXTRA_HEART:
        if (player.hearts < 5) { player.hearts++; }
        break;

    case CIRCLE_LOSE_POINTS:
        StartEffect(circle->type);
        player.points -= circle->pointValue;

        if (player.points < 0) { player.points = 0; }
        break;
    //case CIRCLE_LOSE_HEART:
    //    if (player.hearts > 0) { player.hearts--; }
    //    break;

    case CIRCLE_LOSE_HEART:
        if (selectedLevel != LEVEL_UNLIMITED)
        {
            if (player.hearts > 0)
            {
                player.hearts--;
            }
        }
        break;

    case CIRCLE_LOSE_TIME:
        StartEffect(circle->type);
        player.timeRemaining -= timeChanger;
        if (player.timeRemaining < 0) { player.timeRemaining = 0; }
        break;

    case CIRCLE_DOUBLE_POINTS:
    case CIRCLE_LESS_POINTS:
    case CIRCLE_DARKNESS:
    case CIRCLE_INVERTED_MOUSE:
        StartEffect(circle->type);
        break;
    case CIRCLE_COLOURBLIND:
        circleColour = rand() % 2 + 1;
        StartEffect(circle->type);
        break;
    }
    circle->isActive = 0;

    if (circle->category == CATEGORY_PENALTY || circle->category == CATEGORY_DEBUFF)
    {
        comboCount = 0;
        comboTimer = 0.0f;
    }
    else
    {
        comboCount++;
        comboTimer = COMBO_WINDOW;
    }
}

static int CheckStatus(int target, const Player* player)
{
    // no hearts so lose
    if (player->hearts <= 0) return -1;

    // reached points so win
    if (player->points >= target) return 1;

    // no time so lose
    if (player->timeRemaining <= 0.0f) return -1;

    //default
    return 0;
}

static CircleType RandomCircleType(const CircleType types[], size_t count)
{
    return types[(size_t)rand() % count];
}

static int CreateRandomCircle(void)
{
    for (int i = 0; i < MAX_CIRCLES; i++)
    {
        if (circles[i].isActive == 0)
        {
            //spawning logic
            CircleCategory category;
            int randomNum = rand() % 100;
            circles[i].pointValue =0;
            
            if (selectedMode == MODE_TRICK) {
                if (randomNum < 65) category = CATEGORY_NORMAL;
                else if (randomNum < 70) category = CATEGORY_PENALTY;
                else if (randomNum < 85) category = CATEGORY_BONUS;
                else category = CATEGORY_DEBUFF;
            }
            else {
                if (randomNum < 65) category = CATEGORY_NORMAL;
                else if (randomNum < 85) category = CATEGORY_PENALTY;
                else if (randomNum < 100) category = CATEGORY_BONUS;
            }

            CircleType type = CIRCLE_NORMAL;

            switch (category)
            {
            case CATEGORY_NORMAL:
                type = CIRCLE_NORMAL;
                //circles[i].pointValue = rand() % 80 + 1;
                circles[i].pointValue = 10;
                break;

            case CATEGORY_PENALTY:
                type = RandomCircleType(
                    penaltyTypes,
                    sizeof(penaltyTypes) / sizeof(penaltyTypes[0])
                );
                circles[i].pointValue = 10;
                break;

            case CATEGORY_BONUS:
                type = RandomCircleType(
                    bonusTypes,
                    sizeof(bonusTypes) / sizeof(bonusTypes[0])
                );
                break;

            case CATEGORY_DEBUFF:
                type = RandomCircleType(
                    debuffTypes,
                    sizeof(debuffTypes) / sizeof(debuffTypes[0])
                );
                break;
            }

            float radius = (CP_Image_GetHeight(circleImages[0][1]) / 10.0f) * circleScale;
            float windowWidth = (float)CP_System_GetWindowWidth();
            float windowHeight = (float)CP_System_GetWindowHeight();
            circles[i].radius = radius;
            circleBaseRadius[i] = radius;
            circles[i].type = type;
            circles[i].category = category;

            circles[i].positionX =
                CP_Random_RangeFloat(
                    radius, //left side 
                    windowWidth - radius //right side 
                );

            circles[i].positionY =
                CP_Random_RangeFloat(
                    HUD_HEIGHT + radius, //hud size there for consideration
                    windowHeight - radius
                );

            // random direction + random speed
            float angle = CP_Random_RangeFloat(0.0f, 2.0f * 3.14159265f);
            float speed = CP_Random_RangeFloat(circleMinSpeed, circleMaxSpeed);
            circleVelX[i] = cosf(angle) * speed;
            circleVelY[i] = sinf(angle) * speed;
            circles[i].timeRemaining = (float)(rand() % 5 + 2);
            circleMaxLife[i] = circles[i].timeRemaining;
            circles[i].isActive = 1;

            return i;
        }
    }

    return -1;
}

//static void SetupLevelDifficulty(void)
//{
//    int level = selectedLevel;
//
//    /* Keep level between 1 and 5 */
//    if (level < 1) level = 1; else if (level > 5) level = 5;
//
//    /* Default settings */
//    circleScale = 1.5f;
//    circleMinSpeed = 100.0f;
//    circleMaxSpeed = 200.0f;
//    spawnInterval = 1.0f;
//    levelTimeLimit = 60.0f;
//    targetScore = 200 + (level - 1) * 100;
//
//    if (selectedMode == MODE_AIM)
//    {
//        /* Targets become smaller */
//        circleScale = 1.8f - (level - 1) * 0.25f;
//
//        /* Gradually increase movement */
//        circleMinSpeed = 30.0f + (level - 1) * 20.0f;
//        circleMaxSpeed = 70.0f + (level - 1) * 20.0f;
//
//        spawnInterval = 1.2f;
//    }
//    else if (selectedMode == MODE_RUSH)
//    {
//        /* Keep circle size unchanged */
//        circleScale = 1.5f;
//
//        /* Increase target speed */
//        circleMinSpeed = 80.0f + (level - 1) * 40.0f;
//        circleMaxSpeed = 130.0f + (level - 1) * 40.0f;
//
//        /* Spawn more frequently */
//        spawnInterval = 1.5f - (level - 1) * 0.2f;
//    }
//    else if (selectedMode == MODE_TRICK)
//    {
//        circleScale = 1.5f;
//
//        circleMinSpeed = 80.0f;
//        circleMaxSpeed = 150.0f;
//
//        spawnInterval = 1.0f;
//
//        /* Special effects will be added later */
//    }
//}

static void SetupLevelDifficulty(void)
{
    int level = selectedLevel;

    if (level < 1)
        level = 1;

    /* Default settings */
    circleScale = 1.5f;
    circleMinSpeed = 100.0f;
    circleMaxSpeed = 200.0f;
    spawnInterval = 1.0f;
    levelTimeLimit = 60.0f;

    /* Normal Levels 1-5 */
    if (level <= 5)
    {
        targetScore = 200 + (level - 1) * 100;

        if (selectedMode == MODE_AIM)
        {
            circleScale = 1.8f - (level - 1) * 0.25f;
            circleMinSpeed = 150.0f + (level - 1) * 20.0f;
            circleMaxSpeed = 200.0f + (level - 1) * 20.0f;
            spawnInterval = 1.2f;
        }
        else if (selectedMode == MODE_RUSH)
        {
            circleScale = 1.5f;
            circleMinSpeed = 170.0f + (level - 1) * 40.0f;
            circleMaxSpeed = 220.0f + (level - 1) * 40.0f;
            spawnInterval = 1.5f - (level - 1) * 0.2f;
        }
        else if (selectedMode == MODE_TRICK)
        {
            circleScale = 1.5f;
            circleMinSpeed = 140.0f;
            circleMaxSpeed = 200.0f;
            spawnInterval = 1.0f;
        }
    }
    else if (level == LEVEL_UNLIMITED)
    {
        /* Unlimited starting difficulty */
        targetScore = 200;

        if (selectedMode == MODE_AIM)
        {
            circleScale = 0.8f;
            circleMinSpeed = 230.0f;
            circleMaxSpeed = 280.0f;
            spawnInterval = 1.2f;
        }
        else if (selectedMode == MODE_RUSH)
        {
            circleScale = 1.5f;
            circleMinSpeed = 330.0f;
            circleMaxSpeed = 380.0f;
            spawnInterval = 0.7f;
        }
        else if (selectedMode == MODE_TRICK)
        {
            circleScale = 1.5f;
            circleMinSpeed = 140.0f;
            circleMaxSpeed = 200.0f;
            spawnInterval = 1.0f;
        }
    }

    /* Minimum spawn interval */
    if (spawnInterval < 0.25f)
    {
        spawnInterval = 0.25f;
    }
}

static void UpdateCircles(float dt)
{
    float windowWidth = (float)CP_System_GetWindowWidth();
    float windowHeight = (float)CP_System_GetWindowHeight();

    // move + bounce off screen edges
    for (int i = 0; i < MAX_CIRCLES; i++)
    {
        if (!circles[i].isActive) continue;

        //decreasing time for circles
        circles[i].timeRemaining -= dt;

        //removing circle if time = 0
        if (circles[i].timeRemaining <= 0.0f)
        {
            circles[i].isActive = 0;
            continue;
        }
        float lifeRatio = circles[i].timeRemaining / circleMaxLife[i];
        float shrink = 1.0f;

        if (lifeRatio < SHRINK_START_RATIO)
        {
            float t = lifeRatio / SHRINK_START_RATIO;
            shrink = MIN_SHRINK_SCALE + (1.0f - MIN_SHRINK_SCALE) * t;
        }

        circles[i].radius = circleBaseRadius[i] * shrink;

        circles[i].positionX += circleVelX[i] * dt;
        circles[i].positionY += circleVelY[i] * dt;

        float r = circles[i].radius;

        if (circles[i].positionX < r)
        {
            circles[i].positionX = r;
            circleVelX[i] = fabsf(circleVelX[i]);
        }
        else if (circles[i].positionX > windowWidth - r)
        {
            circles[i].positionX = windowWidth - r;
            circleVelX[i] = -fabsf(circleVelX[i]);
        }

        if (circles[i].positionY < HUD_HEIGHT + r)
        {
            circles[i].positionY = HUD_HEIGHT + r;
            circleVelY[i] = fabsf(circleVelY[i]);
        }
        else if (circles[i].positionY > windowHeight - r)
        {
            circles[i].positionY = windowHeight - r;
            circleVelY[i] = -fabsf(circleVelY[i]);
        }
    }

    // circle vs circle: reverse direction when they bump
    for (int i = 0; i < MAX_CIRCLES; i++)
    {
        if (!circles[i].isActive) continue;

        for (int j = i + 1; j < MAX_CIRCLES; j++)
        {
            if (!circles[j].isActive) continue;

            float dx = circles[j].positionX - circles[i].positionX;
            float dy = circles[j].positionY - circles[i].positionY;
            float minDist = circles[i].radius + circles[j].radius;
            float distSq = dx * dx + dy * dy;

            if (distSq < minDist * minDist)
            {
                float dist = sqrtf(distSq);

                // avoid divide by zero if centers are identical
                if (dist < 0.0001f)
                {
                    dx = 1.0f;
                    dy = 0.0f;
                    dist = 1.0f;
                }

                // push them apart so they don't stay stuck together
                float overlap = (minDist - dist) / 2.0f;
                float nx = dx / dist;
                float ny = dy / dist;

                circles[i].positionX -= nx * overlap;
                circles[i].positionY -= ny * overlap;
                circles[j].positionX += nx * overlap;
                circles[j].positionY += ny * overlap;

                //velocity components along the collision normal
                float viN = circleVelX[i] * nx + circleVelY[i] * ny;
                float vjN = circleVelX[j] * nx + circleVelY[j] * ny;
                //only bounce if they are moving toward each other
                if (viN - vjN > 0.0f)
                {
                    //note each circle speed before collision
                    float speedI = sqrtf(circleVelX[i] * circleVelX[i] + circleVelY[i] * circleVelY[i]);
                    float speedJ = sqrtf(circleVelX[j] * circleVelX[j] + circleVelY[j] * circleVelY[j]);

                    float diff = vjN - viN;
                    circleVelX[i] += diff * nx;
                    circleVelY[i] += diff * ny;
                    circleVelX[j] -= diff * nx;
                    circleVelY[j] -= diff * ny;

                    //give each circle its original speed before collision
                    float newSpeedI = sqrtf(circleVelX[i] * circleVelX[i] + circleVelY[i] * circleVelY[i]);
                    float newSpeedJ = sqrtf(circleVelX[j] * circleVelX[j] + circleVelY[j] * circleVelY[j]);

                    if (newSpeedI > 0.0001f)
                    {
                        circleVelX[i] *= speedI / newSpeedI;
                        circleVelY[i] *= speedI / newSpeedI;
                    }
                    else
                    {
                        circleVelX[i] = -nx * speedI;
                        circleVelY[i] = -ny * speedI;
                    }

                    if (newSpeedJ > 0.0001f)
                    {
                        circleVelX[j] *= speedJ / newSpeedJ;
                        circleVelY[j] *= speedJ / newSpeedJ;
                    }
                    else
                    {
                        circleVelX[j] = nx * speedJ;
                        circleVelY[j] = ny * speedJ;
                    }
                }
            }
        }
    }
    //not necessary but extra check 
    //for (int i = 0; i < MAX_CIRCLES; i++)
    //{
    //    if (!circles[i].isActive)
    //    {
    //        continue;
    //    }

    //    float r = circles[i].radius;

    //    if (circles[i].positionY < HUD_HEIGHT + r)
    //    {
    //        circles[i].positionY = HUD_HEIGHT + r;
    //        circleVelY[i] = fabsf(circleVelY[i]);
    //    }
    //}
}

static void DrawHUD(void)
{
    char text[64];
    const char* modeName = "AIM";

    float windowWidth = (float)CP_System_GetWindowWidth();
    float spacing = windowWidth / 6.0f;
    float y = HUD_HEIGHT/2;

    // HUD background
    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Settings_NoStroke();
    CP_Settings_Fill(CP_Color_Create(8, 18, 30, 220));

    CP_Graphics_DrawRect(windowWidth / 2.0f, y,
        windowWidth, HUD_HEIGHT);

    // Font settings
    CP_Font_Set(gameFont);
    CP_Settings_TextSize(75.0f);
    CP_Settings_TextAlignment(
        CP_TEXT_ALIGN_H_CENTER,
        CP_TEXT_ALIGN_V_MIDDLE
    );

    CP_Settings_NoStroke();
    CP_Settings_Fill(COL_WHITE);

    // Time
    snprintf(text, sizeof(text), "Time: %d",
        (int)ceilf(player.timeRemaining));
    CP_Font_DrawText(text, spacing * 0.5f, y);

    // Points
    snprintf(text, sizeof(text), "Points: %d", player.points);
    CP_Font_DrawText(text, spacing * 1.5f, y);

    // Hearts
    //snprintf(text, sizeof(text), "Hearts: %d", player.hearts);
    //CP_Font_DrawText(text, spacing * 2.5f, y);
    /* Only display hearts in normal Levels 1 E */
    if (selectedLevel != LEVEL_UNLIMITED)
    {
        for (int i = 0; i < player.hearts; i++)
        {
            CP_Image_Draw(
                heartIcon,
                spacing * 2.15f + (i * (CP_Image_GetWidth(heartIcon) * 0.15f)),
                y,
                CP_Image_GetWidth(heartIcon) * 0.15f,
                CP_Image_GetHeight(heartIcon) * 0.15f,
                255
            );
        }
    }

    //Mode
    if (selectedMode == MODE_RUSH)
        modeName = "RUSH";
    else if (selectedMode == MODE_TRICK)
        modeName = "TRICK";

    // Mode
    snprintf(text, sizeof(text), "Mode: %s", modeName);
    CP_Font_DrawText(text, spacing * 3.5f, y);

    /* Level / Unlimited stage */
    if (selectedLevel == LEVEL_UNLIMITED)
    {
        snprintf(text, sizeof(text), "Stage: %d", unlimitedStage);
    }
    else
    {
        snprintf(text, sizeof(text), "Level: %d", selectedLevel);
    }

    CP_Font_DrawText(text, spacing * 4.5f, y);

    // Target
    snprintf(text, sizeof(text), "Target: %d", targetScore);
    CP_Font_DrawText(text, spacing * 5.5f, y);
}

static void DrawCombo(void)
{
    if (comboCount < 2) return;

    char text[48];
    float rx = CP_System_GetWindowWidth() - 20.0f;
    float y = HUD_HEIGHT + 40.0f;
    float barW = 200.0f * (comboTimer / COMBO_WINDOW);

    CP_Font_Set(gameFont);
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_RIGHT, CP_TEXT_ALIGN_V_MIDDLE);
    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Settings_NoStroke();
    CP_Settings_Fill(CP_Color_Create(80, 40, 10, 200));
    CP_Graphics_DrawRect((float)CP_System_GetWindowWidth() * 0.95f, y, (float)CP_System_GetWindowWidth() / 5.0f, (float)CP_System_GetWindowHeight() / 5.0f);

    CP_Settings_Fill(COL_YELLOW);
    CP_Settings_TextSize(70.0f);
    snprintf(text, sizeof(text), "COMBO x%d", comboCount);
    CP_Font_DrawText(text, rx, y);

    CP_Settings_TextSize(40.0f);
    snprintf(text, sizeof(text), "%.1fx points  -  %.1fs", GetComboMultiplier(), comboTimer);
    CP_Font_DrawText(text, rx, y + 40.0f);

    CP_Graphics_DrawRect(rx - barW / 2.0f, y + 70.0f, barW, 8.0f);
}

static const char* GetEffectName(CircleType type)
{
    switch (type)
    {
    case CIRCLE_DOUBLE_POINTS:  return "2X POINTS";
    case CIRCLE_LESS_POINTS:    return "HALF POINTS";
    case CIRCLE_DARKNESS:       return "DARKNESS";
    case CIRCLE_INVERTED_MOUSE: return "INVERTED";
    case CIRCLE_COLOURBLIND:    return "COLOR BLIND";
    case CIRCLE_LOSE_HEART:     return "LIFE LOST";
    case CIRCLE_LOSE_TIME:      return "TIME LOST";
    case CIRCLE_LOSE_POINTS:    return "POINTS LOST";
    default:                    return "";
    }
}

static void DrawEffectsTimer(void)
{
    char text[32];
    const float boxW = CP_System_GetWindowWidth() / 7.0f;
    const float boxH = CP_System_GetWindowHeight() / 8.0f;
    const float gap = 10.0f;
    const float startX = 10.0f;
    const float boxY = HUD_HEIGHT + gap + boxH / 2.0f;

    int slot = 0;

    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Settings_NoStroke();
    CP_Font_Set(gameFont);
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);

    for (int i = 0; i < CIRCLE_TYPE_COUNT; i++)
    {

        if (IsEffectActive(i))
        {
            if (i >= CIRCLE_LOSE_POINTS && i <= CIRCLE_LOSE_TIME) continue;

            float boxX = startX + boxW / 2.0f + slot * (boxW + gap);

            if (i == CIRCLE_DOUBLE_POINTS)
                CP_Settings_Fill(CP_Color_Create(20, 90, 40, 200));
            else
                CP_Settings_Fill(CP_Color_Create(110, 25, 25, 200));
            CP_Graphics_DrawRect(boxX, boxY, boxW, boxH);

            CP_Settings_Fill(COL_WHITE);
            CP_Settings_TextSize(60.0f);
            CP_Font_DrawText(
                GetEffectName(i),
                boxX,
                boxY - 0.10f * boxY);

            float barMax = 0.9f * boxW;

            float barW = (effectTimer[i] / effectTimerMax[i]) * barMax;
            CP_Graphics_DrawRect(boxX, boxY + 0.15f * boxY, barW, boxY / 10.0f);

            slot++;
        };
    }
}

static void DrawEffectsBanner(void)
{
    char text[32];
    const float boxW = CP_System_GetWindowWidth() * 0.2f;
    const float boxH = CP_System_GetWindowHeight() / 8.0f;
    const float gap = 10.0f;
    const float startY = HUD_HEIGHT;
    const float boxX = CP_System_GetWindowWidth() / 2.0f;

    int slot = 0;

    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Settings_NoStroke();
    CP_Font_Set(gameFont);
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);

    for (int i = 0; i < CIRCLE_TYPE_COUNT; i++)
    {
        if (IsEffectActive(i) && (i >= CIRCLE_LOSE_POINTS && i <= CIRCLE_LOSE_TIME)
            )
        {

            float boxY = startY + boxH / 2.0f + slot * (boxH + gap);

            CP_Settings_Fill(CP_Color_Create(110, 25, 25, 200));
            CP_Graphics_DrawRect(boxX, boxY, boxW, boxH);

            CP_Settings_Fill(COL_WHITE);
            CP_Settings_TextSize(80.0f);
            CP_Font_DrawText(
                GetEffectName(i),
                boxX,
                boxY);

            slot++;
        };
    };
}

static void DrawResultScreen(void)
{
    float centerX = CP_System_GetWindowWidth() / 2.0f;
    float centerY = CP_System_GetWindowHeight() / 2.0f;

    float buttonY = centerY + 170.0f;
    float buttonWidth = 310.0f;
    float buttonHeight = 90.0f;

    int canNext = (gameStatus == GAME_WIN && selectedLevel < 5);

    float backX = canNext ? centerX - 335.0f : centerX - 167.5f;
    float retryX = canNext ? centerX : centerX + 167.5f;
    float nextX = centerX + 335.0f;

    int backHover;
    int retryHover;
    int nextHover = 0;

    // Darken background
    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Settings_NoStroke();
    CP_Settings_Fill(CP_Color_Create(0, 0, 0, 180));

    CP_Graphics_DrawRect(
        centerX,
        centerY,
        (float)CP_System_GetWindowWidth(),
        (float)CP_System_GetWindowHeight()
    );

    CP_Font_Set(gameFont);
    CP_Settings_TextAlignment(
        CP_TEXT_ALIGN_H_CENTER,
        CP_TEXT_ALIGN_V_MIDDLE
    );
    CP_Settings_TextSize(120.0f);

    if (gameStatus == GAME_WIN)
    {
        CP_Settings_Fill(COL_GREEN);
        CP_Font_DrawText("YOU WIN!", centerX, centerY);
    }
    else if (gameStatus == GAME_LOSE)
    {
        CP_Settings_Fill(COL_RED);
        CP_Font_DrawText("YOU LOSE!", centerX, centerY);
    }

    // Back to level selection
    backHover = DrawButton(
        backX, buttonY,
        buttonWidth, buttonHeight,
        "LEVELS", COL_RED
    );

    // Retry current level
    retryHover = DrawButton(
        retryX, buttonY,
        buttonWidth, buttonHeight,
        "RETRY", COL_YELLOW
    );

    // // Next level (available after winning, including endless levels)
    if (canNext)
    {
        nextHover = DrawButton(
            nextX, buttonY,
            buttonWidth, buttonHeight,
            "NEXT", COL_GREEN
        );
    }

    if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT))
    {
        if (backHover)
        {
            CP_Sound_Play(buttonSFX);
            CP_Engine_SetNextGameState(
                Level_Selection_Init,
                Level_Selection_Update,
                Level_Selection_Exit
            );
            return;
        }

        if (retryHover)
        {
            playFinish = 0;
            CP_Sound_Play(buttonSFX);
            CP_Engine_SetNextGameStateForced(
                Game_Init,
                Game_Update,
                Game_Exit
            );
            return;
        }

        if (canNext && nextHover)
        {
            selectedLevel++;

            CP_Sound_Play(buttonSFX);
            CP_Engine_SetNextGameStateForced(Game_Init, Game_Update,Game_Exit);
            return;
        }
    }
}

static void DrawPauseMenu(void)
{
    float centerX = CP_System_GetWindowWidth() / 2.0f;
    float centerY = CP_System_GetWindowHeight() / 2.0f;
    float buttonWidth = 500.0f;
    float buttonHeight = 90.0f;

    // Darken screen
    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Settings_NoStroke();
    CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
    CP_Graphics_DrawRect(centerX, centerY,
        (float)CP_System_GetWindowWidth(),
        (float)CP_System_GetWindowHeight());

    CP_Font_Set(gameFont);
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);
    CP_Settings_TextSize(120.0f);
    CP_Settings_Fill(COL_WHITE);

    if (pauseInSettings)
    {
        CP_Font_DrawText("SETTINGS", centerX, centerY - 250.0f);

        Settings_DrawSlider(centerX, centerY - 20.0f);

        int backHover = DrawButton(centerX, centerY + 160.0f, buttonWidth, buttonHeight, "BACK", COL_RED);

        if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) && backHover)
        {
            CP_Sound_Play(buttonSFX);
            pauseInSettings = 0;
        }
        return;
    }

    CP_Font_DrawText("PAUSED", centerX, centerY - 150.0f);

    int resumeHover = DrawButton(centerX, centerY + 20.0f, buttonWidth, buttonHeight, "RESUME", COL_GREEN);
    int settingsHover = DrawButton(centerX, centerY + 140.0f, buttonWidth, buttonHeight, "SETTINGS", COL_YELLOW);
    int menuHover = DrawButton(centerX, centerY + 260.0f, buttonWidth, buttonHeight, "RETURN TO MAIN MENU", COL_RED);

    if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT))
    {
        if (resumeHover)
        {
            CP_Sound_Play(buttonSFX);
            gameStatus = GAME_PLAYING;
        }
        else if (settingsHover)
        {
            CP_Sound_Play(buttonSFX);
            pauseInSettings = 1;
        }
        else if (menuHover)
        {
            CP_Sound_Play(buttonSFX);
            CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
        }
    }
}

static void DrawIntro(void)
{
    char text[96];
    const char* modeName = "AIM";
    const char* tip = "Targets get smaller each level";

    float centerX = CP_System_GetWindowWidth() / 2.0f;
    float centerY = CP_System_GetWindowHeight() / 2.0f;

    if (selectedMode == MODE_RUSH)
    {
        modeName = "RUSH";
        tip = "Targets move and spawn faster each level";
    }
    else if (selectedMode == MODE_TRICK)
    {
        modeName = "TRICK";
        tip = "Watch out for penalties and debuffs";
    }

    // dim the playfield
    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Settings_NoStroke();
    CP_Settings_Fill(CP_Color_Create(0, 0, 0, 200));
    CP_Graphics_DrawRect(centerX, centerY,
        (float)CP_System_GetWindowWidth(),
        (float)CP_System_GetWindowHeight());

    CP_Font_Set(gameFont);
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);

    CP_Settings_Fill(COL_GREEN);
    CP_Settings_TextSize(120.0f);
    snprintf(text, sizeof(text), "%s - LEVEL %d", modeName, selectedLevel);
    CP_Font_DrawText(text, centerX, centerY - 200.0f);

    CP_Settings_Fill(COL_WHITE);
    CP_Settings_TextSize(90.0f);
    snprintf(text, sizeof(text), "Reach %d points in %d seconds", targetScore, (int)levelTimeLimit);
    CP_Font_DrawText(text, centerX, centerY - 60.0f);

    CP_Settings_TextSize(60.0f);
    CP_Font_DrawText(tip, centerX, centerY + 40.0f);

    CP_Settings_Fill(COL_WHITE);
    CP_Settings_TextSize(160.0f);
    snprintf(text, sizeof(text), "%d", (int)ceilf(introTimer));
    CP_Font_DrawText(text, centerX, centerY + 200.0f);
}

void Game_Init(void)
{
    CP_Sound_Free(menuMusic);
    menuMusic = NULL;

    gameStatus = GAME_PLAYING;
    introTimer = INTRO_DURATION;
    pauseInSettings = 0;

    ResetVirtualCursor();

    circleImages[0][CATEGORY_NORMAL] =
        CP_Image_Load("Assets/circleNormal.png");

    circleImages[0][CATEGORY_PENALTY] =
        CP_Image_Load("Assets/circlePenalty.png");

    circleImages[0][CATEGORY_BONUS] =
        CP_Image_Load("Assets/circleBonus.png");

    circleImages[0][CATEGORY_DEBUFF] =
        CP_Image_Load("Assets/circleDebuff.png");

    // all yellow
    circleImages[1][CATEGORY_NORMAL] =
        CP_Image_Load("Assets/circleNormal.png");

    circleImages[1][CATEGORY_PENALTY] =
        CP_Image_Load("Assets/yellowPenalty.png");

    circleImages[1][CATEGORY_BONUS] =
        CP_Image_Load("Assets/yellowPenalty.png");

    circleImages[1][CATEGORY_DEBUFF] =
        CP_Image_Load("Assets/yellowDebuff.png");

    // all red
    circleImages[2][CATEGORY_NORMAL] =
        CP_Image_Load("Assets/redNormal.png");

    circleImages[2][CATEGORY_PENALTY] =
        CP_Image_Load("Assets/circlePenalty.png");

    circleImages[2][CATEGORY_BONUS] =
        CP_Image_Load("Assets/circlePenalty.png");

    circleImages[2][CATEGORY_DEBUFF] =
        CP_Image_Load("Assets/redDebuff.png");

    // load sounds
    circleSounds[CATEGORY_NORMAL] =
        CP_Sound_Load("Assets/pointSFX.mp3");

    circleSounds[CATEGORY_PENALTY] =
        CP_Sound_Load("Assets/penaltySFX.mp3");

    circleSounds[CATEGORY_BONUS] =
        CP_Sound_Load("Assets/bonusSFX.mp3");

    circleSounds[CATEGORY_DEBUFF] =
        CP_Sound_Load("Assets/debuffSFX.mp3");

    CP_System_ShowCursor(0);
    gameFont = CP_Font_Load("Assets/TT Lakes Neue Trial Compressed DemiBold.ttf");
    CP_Font_Set(gameFont);
    CP_Settings_ImageMode(CP_POSITION_CENTER);
    crosshair = CP_Image_Load("Assets/crosshair.bmp");
    darkCursor = CP_Image_Load("Assets/darkCursor.png");
    heartIcon = CP_Image_Load("Assets/heartIcon.png");
    buttonSFX = CP_Sound_Load("Assets/buttonSFX.mp3");
    finishSFX = CP_Sound_Load("Assets/levelFinishSFX.mp3");
    levelMusic = CP_Sound_LoadMusic("Assets/levelMusic.wav");

    /* Configure selected mode and level */
    SetupLevelDifficulty();

    if (selectedLevel == LEVEL_UNLIMITED)
    {
        unlimitedStage = 1;
        targetScore = 200;
        levelTimeLimit = 60.0f;
    }

    /* Initialize player */
    player.points = 0;
    player.hearts = 3;
    player.timeRemaining = levelTimeLimit;
    comboCount = 0;
    comboTimer = 0.0f;
    pointDrainTimer = 0.0f;

    /* Start spawning immediately */
    spawnTimer = 0.0f;

    for (int i = 0; i < MAX_CIRCLES; i++) {
        circles[i].isActive = 0;
    }

    for (int i = 0; i < CIRCLE_TYPE_COUNT; i++)
    {
        effectTimer[i] = 0.0f;
    }

    CP_Sound_PlayAdvanced(levelMusic, 0.5f, 1.0f, TRUE, CP_SOUND_GROUP_MUSIC);
}


static void UpdateUnlimitedProgress(void)
{
    if (selectedLevel != LEVEL_UNLIMITED)
    {
        return;
    }

    /* Check if player reached the current goal */
    if (player.points >= targetScore)
    {
        /* Advance to the next stage */
        if (unlimitedStage < 1000000)
        {
            unlimitedStage++;
        }

        /* Give additional time */
        player.timeRemaining += UNLIMITED_TIME_BONUS;

        if (player.timeRemaining > UNLIMITED_MAX_TIME)
        {
            player.timeRemaining = UNLIMITED_MAX_TIME;
        }

        /* Increase the next target score */
        if (targetScore < 100000000)
        {
            targetScore += 100;
        }

        /* Increase circle movement speed */
        if (circleMinSpeed < 350.0f)
        {
            circleMinSpeed += 10.0f;

            if (circleMinSpeed > 350.0f)
                circleMinSpeed = 350.0f;
        }

        if (circleMaxSpeed < 450.0f)
        {
            circleMaxSpeed += 10.0f;

            if (circleMaxSpeed > 450.0f)
                circleMaxSpeed = 450.0f;
        }

        /* Reduce spawn interval */
        if (spawnInterval > 0.3f)
        {
            spawnInterval -= 0.03f;

            if (spawnInterval < 0.3f)
                spawnInterval = 0.3f;
        }

        /* Apply faster spawning */
        if (spawnTimer > spawnInterval)
        {
            spawnTimer = spawnInterval;
        }
    }
}

void Game_Update(void)
{
    CP_Graphics_ClearBackground(COL_BG);

    float dt = CP_System_GetDt();

    // set mouse coordinates
    //mouseX = (!IsEffectActive(CIRCLE_INVERTED_MOUSE) || gameStatus != GAME_PLAYING) ? CP_Input_GetMouseX() : CP_System_GetWindowWidth() - CP_Input_GetMouseX();
    //mouseY = (!IsEffectActive(CIRCLE_INVERTED_MOUSE) || gameStatus != GAME_PLAYING) ? CP_Input_GetMouseY() : CP_System_GetWindowHeight() - CP_Input_GetMouseY();
    float w = (float)CP_System_GetWindowWidth();
    float h = (float)CP_System_GetWindowHeight();
    float cx, cy;

    UpdateVirtualCursor(CP_System_GetWindowFocus(), &cx, &cy);

    g_cursorX = cx;
    g_cursorY = cy;

    if (IsEffectActive(CIRCLE_INVERTED_MOUSE) && gameStatus == GAME_PLAYING)
    {
        mouseX = w - cx;
        mouseY = h - cy;
    }
    else
    {
        mouseX = cx;
        mouseY = cy;
    }
    //pause game
    if (CP_Input_KeyTriggered(KEY_ESCAPE))
    {
        if (gameStatus == GAME_PLAYING)
        {
            gameStatus = GAME_PAUSED;
            pauseInSettings = 0;
        }
        else if (gameStatus == GAME_PAUSED)
        {
            if (pauseInSettings) pauseInSettings = 0;
            else gameStatus = GAME_PLAYING;
        }
    }

    // count down the intro (only while not paused)
    int introActive = (introTimer > 0.0f);
    if (gameStatus == GAME_PLAYING && introActive)
    {
        introTimer -= dt;
        if (introTimer < 0.0f) introTimer = 0.0f;
    }

    //Game status for freeze
    if (gameStatus == GAME_PLAYING && !introActive)
    {

        // Update timer
        player.timeRemaining -= dt;
        pointDrainTimer += dt;
        frameTimer += dt;
        while (pointDrainTimer >= POINT_DRAIN_INTERVAL)
        {
            pointDrainTimer -= POINT_DRAIN_INTERVAL;
            player.points -= POINT_DRAIN_AMOUNT;
        }
        if (player.points < 0) player.points = 0;

        //upddate effects
        UpdateEffects(dt);
        UpdateCombo(dt);

        if (player.timeRemaining < 0.0f)
        {
            player.timeRemaining = 0.0f;
        }

        // Update spawn timer
        spawnTimer -= dt;

        if (spawnTimer <= 0.0f)
        {
            CreateRandomCircle();
            spawnTimer = spawnInterval;
        }

        // Update circle movement and collisions
        UpdateCircles(dt);

        if (!IsEffectActive(CIRCLE_COLOURBLIND))
        {
            circleColour = 0;
        };

        //Mouse click on circle
        if (CP_Input_MouseClicked())
        {
            int clickedIndex = FindClickedCircle(
                circles,
                MAX_CIRCLES,
                mouseX,
                mouseY
            );

            if (clickedIndex != -1)
            {
                ApplyCircleEffect(&circles[clickedIndex]);
                CP_Sound_PlayAdvanced(circleSounds[circles[clickedIndex].category], 1.0f, 1.0f, FALSE, CP_SOUND_GROUP_SFX);

                circleFrame++;
                frameTimer = 0.0f;

                circleFrame = (circleFrame >= frameTotal) ? 0 : circleFrame;
                CP_Image_DrawSubImage
                (
                    circleImages[circleColour][circles[clickedIndex].category],
                    circles[clickedIndex].positionX,
                    circles[clickedIndex].positionY,
                    circles[clickedIndex].radius * 2.0f * 1.2f,
                    circles[clickedIndex].radius * 2.0f * 1.2f,
                    (frameTotal - 1) * 500.0f,
                    0.0f,
                    frameTotal * 500.0f,
                    500.0f,
                    255
                );
            }
        }


        if (selectedLevel == LEVEL_UNLIMITED)
        {
            if (player.timeRemaining <= 0.0f)
            {
                gameStatus = GAME_LOSE;
            }
            else
            {
                UpdateUnlimitedProgress();
            }
        }
        else
        {
            /* Normal Levels 1 E */
            int status = CheckStatus(targetScore, &player);

            if (status == 1)
            {
                gameStatus = GAME_WIN;

                /* Unlock Unlimited after completing Level 5 */
                if (selectedLevel == 5)
                {
                    unlimitedUnlocked[selectedMode] = 1;
                }
            }
            else if (status == -1)
            {
                gameStatus = GAME_LOSE;
            }
        }
    }

    //circle gene
    for (int i = 0; i < MAX_CIRCLES; i++)
    {
        if (circles[i].isActive)
        {
            CP_Image_DrawSubImage
            (
                circleImages[circleColour][circles[i].category],
                circles[i].positionX,
                circles[i].positionY,
                circles[i].radius * 2.0f,
                circles[i].radius * 2.0f,
                0 * 500.0f,
                0.0f,
                500.0f,
                500.0f,
                255
            );
        }
    }

    if (IsEffectActive(CIRCLE_DARKNESS))
    {

        CP_Image_Draw(
            darkCursor, 
            mouseX, 
            mouseY, 
            CP_Image_GetWidth(darkCursor) * 
            CP_Math_ClampFloat((effectTimerMax[CIRCLE_DARKNESS] / effectTimer[CIRCLE_DARKNESS]), 0.0f, 2.0f),
            CP_Image_GetHeight(darkCursor) * 
            CP_Math_ClampFloat((effectTimerMax[CIRCLE_DARKNESS] / effectTimer[CIRCLE_DARKNESS]), 0.0f, 2.0f),
            255
        );
    };

    // screen for win or lose
    if (gameStatus == GAME_WIN || gameStatus == GAME_LOSE)
    {
        if (playFinish == 0) CP_Sound_Play(finishSFX);
        playFinish = 1;
        CP_Sound_StopGroup(CP_SOUND_GROUP_MUSIC);
        DrawResultScreen();
    }

    if (gameStatus == GAME_PAUSED)
    {
        DrawPauseMenu();
    }

    if (gameStatus == GAME_PLAYING && introTimer > 0.0f)
    {
        DrawIntro();
    }

    LockMouse(CP_System_GetWindowFocus());

    DrawCursor(
        crosshair,
        mouseX,
        mouseY
    );

    if (gameStatus == GAME_PLAYING && introTimer <= 0.0f)
    {
        DrawEffectsTimer();
        DrawEffectsBanner();
        DrawCombo();

        if (0.0f <= player.timeRemaining && player.timeRemaining <= 5.0f)
        {
            char text[32];
            sprintf_s(text, sizeof(text), "%.2f", ceilf(player.timeRemaining));
            CP_Settings_TextSize(200.0f);
            CP_Settings_Fill(COL_RED);
            CP_Font_DrawText(text, CP_System_GetWindowWidth() / 2.0f, CP_System_GetWindowHeight() / 2.0f);
        }
    };

    // HUD
    DrawHUD();
}

void Game_Exit(void) 
{
    LockMouse(0);
    CP_Font_Free(gameFont);
    CP_Image_Free(crosshair);
    CP_Image_Free(darkCursor);
    CP_Image_Free(heartIcon);
    CP_Sound_Free(buttonSFX);
    CP_Sound_Free(finishSFX);
    CP_Sound_Free(levelMusic);

    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            CP_Image_Free(circleImages[i][j]);
        };
    };

    for (int i = 0; i < 4; i++)
    {
        CP_Sound_Free(circleSounds[i]);
    };
}