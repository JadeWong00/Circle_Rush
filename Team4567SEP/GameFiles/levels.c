//---------------------------------------------------------
// file:	levels.c
// author:	Team 4567
// email:	na
//
// brief:	na
//
// Copyright © 2026 DigiPen, All rights reserved.
//---------------------------------------------------------

#include <stdio.h>
#include "cprocessing.h"
#include "levels.h"
#include "mainmenu.h"
#include "game.h"
#include "utils.h"

/* Button dimensions */
#define MODE_WIDTH 350.0f
#define MODE_HEIGHT 110.0f
#define LEVEL_WIDTH 190.0f
#define LEVEL_HEIGHT 110.0f
#define BACK_WIDTH 220.0f
#define BACK_HEIGHT 80.0f

/* Store selected mode and level */
GameMode selectedMode = MODE_AIM;
int selectedLevel = 1;

/* Screen font */
static CP_Font levelFont;

/* Custom cursor */
static CP_Image levelCursor;

/* Apply transparency to a colour */
static CP_Color WithAlpha(CP_Color color, int alpha)
{
    return CP_Color_Create(
        color.r,
        color.g,
        color.b,
        (unsigned char)alpha
    );
}

/*same hover style as Main Menu buttons.*/
static int DrawSelectionButton(
    float x,
    float y,
    float width,
    float height,
    const char* label,
    CP_Color color)
{
    float mouseX = CP_Input_GetMouseX();
    float mouseY = CP_Input_GetMouseY();

    int hovered = IsAreaClicked(
        x, y, width, height,
        mouseX, mouseY
    );

    /* Border */
    CP_Settings_StrokeWeight(
        hovered ? 5.0f : 3.0f
    );

    CP_Settings_Stroke(color);

    /* Background - same as Main Menu */
    CP_Settings_Fill(
        hovered
        ? WithAlpha(color, 90)
        : CP_Color_Create(8, 18, 30, 255)
    );

    CP_Graphics_DrawRect(
        x, y, width, height
    );

    /* Text - same as Main Menu */
    CP_Settings_NoStroke();

    CP_Settings_Fill(
        hovered ? COL_WHITE : color
    );

    CP_Settings_TextSize(75.0f);

    CP_Font_DrawText(label, x, y);

    return hovered;
}

/* MODE SELECTION */

void Mode_Selection_Init(void)
{
    levelFont = CP_Font_Load(
        "Assets/TT Lakes Neue Trial Compressed DemiBold.ttf"
    );

    /* Hide Windows cursor */
    CP_System_ShowCursor(0);

    /* Load custom cursor */
    levelCursor = CP_Image_Load(
        "Assets/curDefault.bmp"
    );

    CP_Settings_ImageMode(CP_POSITION_CENTER);
}

void Mode_Selection_Update(void)
{
    float centerX = CP_System_GetWindowWidth() / 2.0f;

    int aimHover;
    int rushHover;
    int trickHover;
    int backHover;

    CP_Graphics_ClearBackground(COL_BG);

    CP_Settings_RectMode(
        CP_POSITION_CENTER
    );

    CP_Font_Set(levelFont);

    CP_Settings_TextAlignment(
        CP_TEXT_ALIGN_H_CENTER,
        CP_TEXT_ALIGN_V_MIDDLE
    );

    /* Title */
    CP_Settings_NoStroke();
    CP_Settings_Fill(COL_GREEN);
    CP_Settings_TextSize(100.0f);

    CP_Font_DrawText(
        "SELECT MODE",
        centerX, 150.0f
    );

    /* AIM */
    aimHover = DrawSelectionButton(
        centerX, 340.0f,
        MODE_WIDTH, MODE_HEIGHT,
        "AIM",
        COL_GREEN
    );

    /* RUSH */
    rushHover = DrawSelectionButton(
        centerX, 490.0f,
        MODE_WIDTH, MODE_HEIGHT,
        "RUSH",
        CP_Color_Create(255, 190, 60, 255)
    );

    /* TRICK */
    trickHover = DrawSelectionButton(
        centerX, 640.0f,
        MODE_WIDTH, MODE_HEIGHT,
        "TRICK",
        CP_Color_Create(180, 120, 255, 255)
    );

    /* BACK */
    backHover = DrawSelectionButton(
        150.0f, 805.0f,
        BACK_WIDTH, BACK_HEIGHT,
        "BACK",
        COL_RED
    );

    /* Draw custom cursor */
    DrawCursor(levelCursor);

    /* Handle mouse clicks */
    if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT))
    {
        if (aimHover)
        {
            selectedMode = MODE_AIM;

            CP_Engine_SetNextGameState(
                Level_Selection_Init,
                Level_Selection_Update,
                Level_Selection_Exit
            );
        }
        else if (rushHover)
        {
            selectedMode = MODE_RUSH;

            CP_Engine_SetNextGameState(
                Level_Selection_Init,
                Level_Selection_Update,
                Level_Selection_Exit
            );
        }
        else if (trickHover)
        {
            selectedMode = MODE_TRICK;

            CP_Engine_SetNextGameState(
                Level_Selection_Init,
                Level_Selection_Update,
                Level_Selection_Exit
            );
        }
        else if (backHover)
        {
            CP_Engine_SetNextGameState(
                Main_Menu_Init,
                Main_Menu_Update,
                Main_Menu_Exit
            );
        }
    }
}

void Mode_Selection_Exit(void)
{
    CP_Font_Free(levelFont);
    CP_Image_Free(levelCursor);
}

/* LEVEL SELECTION */

void Level_Selection_Init(void)
{
    levelFont = CP_Font_Load(
        "Assets/TT Lakes Neue Trial Compressed DemiBold.ttf"
    );

    /* Hide Windows cursor */
    CP_System_ShowCursor(0);

    /* Load custom cursor */
    levelCursor = CP_Image_Load(
        "Assets/curDefault.bmp"
    );

    CP_Settings_ImageMode(CP_POSITION_CENTER);
}

void Level_Selection_Update(void)
{
    float centerX =
        CP_System_GetWindowWidth() / 2.0f;

    char title[64];
    char levelText[16];

    int hovered[5];
    int backHover;

    const char* modeName = "AIM";

    CP_Graphics_ClearBackground(COL_BG);

    CP_Settings_RectMode(
        CP_POSITION_CENTER
    );

    CP_Font_Set(levelFont);

    CP_Settings_TextAlignment(
        CP_TEXT_ALIGN_H_CENTER,
        CP_TEXT_ALIGN_V_MIDDLE
    );

    /* Determine selected mode */
    if (selectedMode == MODE_RUSH)
    {
        modeName = "RUSH";
    }
    else if (selectedMode == MODE_TRICK)
    {
        modeName = "TRICK";
    }

    /* Title */
    snprintf(
        title,
        sizeof(title),
        "%s - SELECT LEVEL",
        modeName
    );

    CP_Settings_NoStroke();
    CP_Settings_Fill(COL_GREEN);
    CP_Settings_TextSize(90.0f);

    CP_Font_DrawText(
        title,
        centerX, 180.0f
    );

    /* Draw Level 1 - Level 5 buttons */
    for (int i = 0; i < 5; i++)
    {
        float x = 280.0f + i * 260.0f;

        snprintf(
            levelText,
            sizeof(levelText),
            "%d",
            i + 1
        );

        hovered[i] = DrawSelectionButton(
            x, 450.0f,
            LEVEL_WIDTH,
            LEVEL_HEIGHT,
            levelText,
            COL_GREEN
        );
    }

    /* BACK */
    backHover = DrawSelectionButton(
        150.0f, 805.0f,
        BACK_WIDTH, BACK_HEIGHT,
        "BACK",
        COL_RED
    );

    /* Draw custom cursor */
    DrawCursor(levelCursor);

    /* Handle mouse clicks */
    if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT))
    {
        if (backHover)
        {
            CP_Engine_SetNextGameState(
                Mode_Selection_Init,
                Mode_Selection_Update,
                Mode_Selection_Exit
            );

            return;
        }

        for (int i = 0; i < 5; i++)
        {
            if (hovered[i])
            {
                selectedLevel = i + 1;

                CP_Engine_SetNextGameState(
                    Game_Init,
                    Game_Update,
                    Game_Exit
                );

                return;
            }
        }
    }
}

void Level_Selection_Exit(void)
{
    CP_Font_Free(levelFont);
    CP_Image_Free(levelCursor);
}