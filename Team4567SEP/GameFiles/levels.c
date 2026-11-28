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
int unlimitedUnlocked[3] = { 0, 0, 0 };

/* Screen font */
static CP_Font levelFont;

/* Custom cursor and instructions menu */
static CP_Image levelCursor, howTo;
int howToActive = 0;

static CP_Sound buttonSFX;

/* MODE SELECTION */

void Mode_Selection_Init(void)
{
    levelFont = CP_Font_Load("Assets/TT Lakes Neue Trial Compressed DemiBold.ttf");
    buttonSFX = CP_Sound_Load("Assets/buttonSFX.mp3");

    /* Hide Windows cursor */
    CP_System_ShowCursor(0);

    /* Load custom cursor */
    levelCursor = CP_Image_Load("Assets/curDefault.bmp");
    howTo = CP_Image_Load("Assets/instructions.png");
    CP_Settings_ImageMode(CP_POSITION_CORNER);
    howToActive = 0;
}

void Mode_Selection_Update(void)
{
    UpdateMenuCursor();


    float centerX = CP_System_GetWindowWidth() / 2.0f;

    int aimHover;
    int rushHover;
    int trickHover;
    int backHover;
    int howtoHover, doneHover;

    CP_Graphics_ClearBackground(COL_BG);

    CP_Settings_RectMode(CP_POSITION_CENTER);

    CP_Font_Set(levelFont);

    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);

    /* Title */
    CP_Settings_NoStroke();
    CP_Settings_Fill(COL_GREEN);
    CP_Settings_TextSize(100.0f);

    CP_Font_DrawText("SELECT MODE", centerX, 150.0f);

    /* AIM */
    aimHover = DrawButton(
        centerX, 340.0f,
        MODE_WIDTH, MODE_HEIGHT,
        "AIM",
        COL_GREEN
    );

    /* RUSH */
    rushHover = DrawButton(
        centerX, 490.0f,
        MODE_WIDTH, MODE_HEIGHT,
        "RUSH",
        COL_YELLOW
    );

    /* TRICK */
    trickHover = DrawButton(
        centerX, 640.0f,
        MODE_WIDTH, MODE_HEIGHT,
        "TRICK",
        COL_PURPLE
    );

    /* BACK */
    backHover = DrawButton(
        150.0f, 805.0f,
        BACK_WIDTH, BACK_HEIGHT,
        "BACK",
        COL_RED
    );

    howtoHover = DrawButton(
        (float)CP_System_GetWindowWidth() - 200.0f, 805.0f,
        1.5 * BACK_WIDTH, BACK_HEIGHT,
        "HOW TO PLAY",
        COL_GREEN
    );

    if (howToActive)
    {
        CP_Image_Draw(howTo, 0.0f, 0.0f, (float)CP_Image_GetWidth(howTo), (float)CP_Image_GetHeight(howTo), 255);

        doneHover = DrawButton(
            centerX, 805.0f,
            BACK_WIDTH, BACK_HEIGHT,
            "GOT IT",
            COL_GREEN);

        if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) && doneHover)
        {
            CP_Sound_Play(buttonSFX);
            howToActive = 0;
        };
    };

    /* Draw custom cursor */
    DrawCursor(levelCursor, g_cursorX, g_cursorY);

    /* Handle mouse clicks */
    if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT))
    {
        if (backHover)
        {
            CP_Sound_Play(buttonSFX);
            CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
        }
        else if (howtoHover)
        {
            CP_Sound_Play(buttonSFX);
            howToActive = 1;
        }
        else
        {
            if (aimHover || rushHover || trickHover)
            {
                if (aimHover) selectedMode = MODE_AIM;
                else if (rushHover) selectedMode = MODE_RUSH;
                else if (trickHover) selectedMode = MODE_TRICK;

                CP_Sound_Play(buttonSFX);
                CP_Engine_SetNextGameState(Level_Selection_Init, Level_Selection_Update, Level_Selection_Exit);
            };
        };
    };
}


void Mode_Selection_Exit(void)
{
    CP_Font_Free(levelFont);
    CP_Sound_Free(buttonSFX);
    
    CP_Image_Free(levelCursor);
    CP_Image_Free(howTo);
}

/* LEVEL SELECTION */

void Level_Selection_Init(void)
{
    levelFont = CP_Font_Load("Assets/TT Lakes Neue Trial Compressed DemiBold.ttf");

    /* Hide Windows cursor */
    CP_System_ShowCursor(0);

    /* Load custom cursor */
    levelCursor = CP_Image_Load("Assets/curDefault.bmp");
    CP_Settings_ImageMode(CP_POSITION_CORNER);

    buttonSFX = CP_Sound_Load("Assets/buttonSFX.mp3");
}

void Level_Selection_Update(void)
{
    UpdateMenuCursor();
    //LockMouse(CP_System_GetWindowFocus());
    float centerX = CP_System_GetWindowWidth() / 2.0f;

    char title[64];
    char levelText[16];

    int hovered[5];
    int backHover;

    const char* modeName = "AIM";

    CP_Graphics_ClearBackground(COL_BG);

    CP_Settings_RectMode(CP_POSITION_CENTER);

    CP_Font_Set(levelFont);

    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER,CP_TEXT_ALIGN_V_MIDDLE);

    /* Determine selected mode */
    if (selectedMode == MODE_RUSH) modeName = "RUSH";
    else if (selectedMode == MODE_TRICK) modeName = "TRICK";

    /* Title */
    snprintf(title, sizeof(title), "%s - SELECT LEVEL", modeName);

    CP_Settings_NoStroke();
    CP_Settings_Fill(COL_GREEN);
    CP_Settings_TextSize(90.0f);

    CP_Font_DrawText(title,centerX, 180.0f);

    /* Draw Level 1 - Level 5 buttons */
    for (int i = 0; i < 5; i++)
    {
        float x = 280.0f + i * 260.0f;

        snprintf(levelText,sizeof(levelText),"%d", i + 1);

        hovered[i] = DrawButton(
            x, 450.0f,
            LEVEL_WIDTH,
            LEVEL_HEIGHT,
            levelText,
            COL_GREEN
        );
    }

    int unlimitedHover = DrawButton(
        centerX,
        620.0f,
        400.0f,
        100.0f,
        "UNLIMITED",
        COL_GREEN
    );

    /* BACK */
    backHover = DrawButton(
        150.0f, 805.0f,
        BACK_WIDTH, BACK_HEIGHT,
        "BACK",
        COL_RED
    );

    /* Draw custom cursor */
    DrawCursor(levelCursor, g_cursorX, g_cursorY);

    /* Handle mouse clicks */
    if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT))
    {
        if (backHover)
        {
            CP_Sound_Play(buttonSFX);
            CP_Engine_SetNextGameState(Mode_Selection_Init,Mode_Selection_Update,Mode_Selection_Exit);

            return;
        }

        for (int i = 0; i < 5; i++)
        {
            if (hovered[i])
            {
                selectedLevel = i + 1;
                CP_Sound_Play(buttonSFX);
                CP_Engine_SetNextGameState(Game_Init,Game_Update,Game_Exit);

                return;
            }
        }

        if (unlimitedHover)
        {
            selectedLevel = LEVEL_UNLIMITED;

            CP_Sound_Play(buttonSFX);

            CP_Engine_SetNextGameState(
                Game_Init,
                Game_Update,
                Game_Exit
            );

            return;
        }
    }
}

void Level_Selection_Exit(void)
{
    LockMouse(0);
    CP_Font_Free(levelFont);
    CP_Image_Free(levelCursor);
    CP_Sound_Free(buttonSFX);
}