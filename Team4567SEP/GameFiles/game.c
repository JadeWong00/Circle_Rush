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

Player player;
CP_Font gameFont;
CP_Image crossA, crossB, circleNormal;
float spawnTimer;
#define MAX_CIRCLES 10

CircleTarget circles[MAX_CIRCLES];

int CreateRandomCircle(CircleType type)
{
    for (int i = 0; i < MAX_CIRCLES; i++)
    {
        if (circles[i].isActive == 0)
        {
            float radius = CP_Image_GetHeight(circleNormal) / 2.0f;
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


static void DrawHUD(void)
{
    char text[64];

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
}


void Game_Init(void)
{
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