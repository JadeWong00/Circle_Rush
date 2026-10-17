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

static Player player;
static CP_Font gameFont;
static float spawnTimer;
#define MAX_CIRCLES 10

static CircleTarget circles[MAX_CIRCLES];

static int CreateRandomCircle(CircleType type)
{
    for (int i = 0; i < MAX_CIRCLES; i++)
    {
        if (circles[i].isActive == 0)
        {
            float radius = 40.0f;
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
            circles[i].isActive = 1;

            return i;
        }
    }

    return -1;
}


void Game_Init(void)
{
    gameFont = CP_Font_Load("Assets/Exo2-Regular.ttf");
    CP_Font_Set(gameFont);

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
    CP_Color backgroundColor =
        CP_Color_Create(248, 224, 164, 255);

    CP_Graphics_ClearBackground(backgroundColor);
    player.timeRemaining -= CP_System_GetDt();
    
    spawnTimer -= CP_System_GetDt();

    if (spawnTimer <= 0.0f)
    {
        CreateRandomCircle(CIRCLE_NORMAL);
        spawnTimer = 1.0f;
    }

    for (int i = 0; i < MAX_CIRCLES; i++)
    {
        if (circles[i].isActive)
        {
            CP_Settings_Fill(circles[i].color);

            CP_Graphics_DrawCircle(
                circles[i].positionX,
                circles[i].positionY,
                circles[i].radius * 2.0f
            );
        }
    }



}

void Game_Exit(void) {
    CP_Font_Free(gameFont);
}