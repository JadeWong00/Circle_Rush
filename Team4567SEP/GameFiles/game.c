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

Player player;
CP_Font gameFont;
CP_Image crossA, crossB, circleNormal;
float spawnTimer;
#define MAX_CIRCLES 10
#define CIRCLE_SCALE 1.5f
#define CIRCLE_MIN_SPEED 100.0f
#define CIRCLE_MAX_SPEED 200.0f

float circleVelX[MAX_CIRCLES];
float circleVelY[MAX_CIRCLES];

CircleTarget circles[MAX_CIRCLES];

int CreateRandomCircle(CircleType type)
{
    for (int i = 0; i < MAX_CIRCLES; i++)
    {
        if (circles[i].isActive == 0)
        {
            float radius = (CP_Image_GetHeight(circleNormal) / 2.0f) * CIRCLE_SCALE;
            float windowWidth =
                (float)CP_System_GetWindowWidth();
            float windowHeight =
                (float)CP_System_GetWindowHeight();

            circles[i].radius = radius;

            circles[i].positionX =
                CP_Random_RangeFloat(
                    radius, //left side 
                    windowWidth - radius //right side 
                );

            circles[i].positionY =
                CP_Random_RangeFloat(
                    radius,//top
                    windowHeight - radius //bottom
                );

            circles[i].pointValue = rand() % 100 + 1;
            circles[i].type = type;
            circles[i].color =
                CP_Color_Create(255, 0, 0, 255);

            // random direction + random speed
            float angle = CP_Random_RangeFloat(0.0f, 2.0f * 3.14159265f);
            float speed = CP_Random_RangeFloat(CIRCLE_MIN_SPEED, CIRCLE_MAX_SPEED);
            circleVelX[i] = cosf(angle) * speed;
            circleVelY[i] = sinf(angle) * speed;
            circles[i].isActive = 1;

            return i;
        }
    }

    return -1;
}
static void UpdateCircles(float dt)
{
    float windowWidth = (float)CP_System_GetWindowWidth();
    float windowHeight = (float)CP_System_GetWindowHeight();

    // move + bounce off screen edges
    for (int i = 0; i < MAX_CIRCLES; i++)
    {
        if (!circles[i].isActive) continue;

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

        if (circles[i].positionY < r)
        {
            circles[i].positionY = r;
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

                // go the opposite direction
                circleVelX[i] = -circleVelX[i];
                circleVelY[i] = -circleVelY[i];
                circleVelX[j] = -circleVelX[j];
                circleVelY[j] = -circleVelY[j];
            }
        }
    }
}

static void DrawHUD(void)
{
    char text[64];
    const char* modeName = "AIM";

    CP_Font_Set(gameFont);
    CP_Settings_TextSize(36.0f);
    CP_Settings_TextAlignment(
        CP_TEXT_ALIGN_H_LEFT,
        CP_TEXT_ALIGN_V_TOP
    );

    CP_Settings_NoStroke();
    CP_Settings_Fill(COL_WHITE);

    snprintf(
        text,
        sizeof(text),
        "Time: %d",
        (int)ceilf(player.timeRemaining)
    );
    CP_Font_DrawText(text, 20.0f, 20.0f);

    snprintf(
        text,
        sizeof(text),
        "Points: %d",
        player.points
    );
    CP_Font_DrawText(text, 20.0f, 65.0f);

    snprintf(
        text,
        sizeof(text),
        "Hearts: %d",
        player.hearts
    );
    CP_Font_DrawText(text, 20.0f, 110.0f);

    /* Determine selected game mode */
    if (selectedMode == MODE_AIM)
    {
        modeName = "AIM";
    }
    else if (selectedMode == MODE_RUSH)
    {
        modeName = "RUSH";
    }
    else if (selectedMode == MODE_TRICK)
    {
        modeName = "TRICK";
    }

    /* Display selected mode */
    snprintf(
        text,
        sizeof(text),
        "Mode: %s",
        modeName
    );

    CP_Font_DrawText(text, 20.0f, 155.0f);

    /* Display selected level */
    snprintf(
        text,
        sizeof(text),
        "Level: %d",
        selectedLevel
    );

    CP_Font_DrawText(text, 20.0f, 200.0f);
}


void Game_Init(void)
{
    CP_System_ShowCursor(0);
    gameFont = CP_Font_Load("Assets/TT Lakes Neue Trial Compressed DemiBold.ttf");
    CP_Font_Set(gameFont);
    CP_Settings_ImageMode(CP_POSITION_CENTER);
    crossA = CP_Image_Load("Assets/curCrossA.bmp");
    crossB = CP_Image_Load("Assets/curCrossB.bmp");
    circleNormal = CP_Image_Load("Assets/circleNormal.png");

    player.points = 0;
    player.hearts = 3;
    player.timeRemaining = 90.0f;
    spawnTimer = 0.0f;

    for (int i = 0; i < MAX_CIRCLES; i++)
    {
        circles[i].isActive = 0;
    }

}


void Game_Update(void)
{
    CP_Graphics_ClearBackground(COL_BG);
    player.timeRemaining -= CP_System_GetDt();

    if (player.timeRemaining < 0.0f)
    {
        player.timeRemaining = 0.0f;
    }
    spawnTimer -= CP_System_GetDt();

    if (spawnTimer <= 0.0f)
    {
        CreateRandomCircle(CIRCLE_NORMAL);
        spawnTimer = 1.0f;
    }

    UpdateCircles(CP_System_GetDt());

    for (int i = 0; i < MAX_CIRCLES; i++)
    {
        if (circles[i].isActive)
        {
            CP_Settings_Fill(circles[i].color);

            CP_Image_Draw(
                circleNormal,
                circles[i].positionX,
                circles[i].positionY,
                circles[i].radius * 2.0f,
                circles[i].radius * 2.0f,
                255
            );
        }
    }
    if (CP_Input_MouseClicked())
    {
        int clickedIndex = FindClickedCircle(
            circles,
            MAX_CIRCLES,
            CP_Input_GetMouseX(),
            CP_Input_GetMouseY()
        );

        if (clickedIndex != -1)
        {
            player.points += circles[clickedIndex].pointValue;
            circles[clickedIndex].isActive = 0;
        }
    }

    DrawHUD();
    DrawCursor(crossB);
}

void Game_Exit(void) {
    CP_Font_Free(gameFont);
    CP_Image_Free(crossA);
    CP_Image_Free(crossB);
    CP_Image_Free(circleNormal);
}