
//---------------------------------------------------------
// file:    credits.c
// author:  Team 4567
//
// brief:   Movie-style scrolling credits for Circle Rush.
//
// Copyright © 2026 DigiPen, All rights reserved.
//---------------------------------------------------------

#include "cprocessing.h"
#include "credits.h"
#include "mainMenu.h"
#include "utils.h"

/* Credits settings */
#define CREDITS_SCROLL_SPEED 90.0f

#define BACK_WIDTH 220.0f
#define BACK_HEIGHT 80.0f

/* Last text position */
#define CREDITS_END_OFFSET 1950.0f
static CP_Image digiPenLogo;

static CP_Font creditsFont;
static CP_Image creditsCursor;
static float creditsY;

/* Helper function to draw centred text */
static void DrawCreditText(
    const char* text,
    float centerX,
    float y,
    float fontSize,
    CP_Color color)
{
    CP_Settings_NoStroke();
    CP_Settings_Fill(color);
    CP_Settings_TextSize(fontSize);

    CP_Font_DrawText(text, centerX, y);
}

/* Initialize Credits screen */
void Credits_Init(void)
{
    digiPenLogo = CP_Image_Load("Assets/DigiPen_Singapore_WEB_WHITE.png");
    creditsFont = CP_Font_Load("Assets/TT Lakes Neue Trial Compressed DemiBold.ttf");

    creditsCursor = CP_Image_Load("Assets/curDefault.bmp");

    CP_System_ShowCursor(0);
    CP_Settings_ImageMode(CP_POSITION_CORNER);

    /* Start credits at the bottom */
    creditsY = (float)CP_System_GetWindowHeight() + 50.0f;

    menuMusic = CP_Sound_LoadMusic("Assets/menuMusic.wav");
    CP_Sound_PlayAdvanced(menuMusic, 0.2f, 0.8f, TRUE, CP_SOUND_GROUP_MUSIC);
}

/* Update Credits screen */
void Credits_Update(void)
{
    UpdateMenuCursor();

    float centerX = CP_System_GetWindowWidth() / 2.0f;
    float windowHeight = (float)CP_System_GetWindowHeight();

    int backHover;

    /* Background */
    CP_Graphics_ClearBackground(COL_BG);

    CP_Font_Set(creditsFont);

    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER,CP_TEXT_ALIGN_V_MIDDLE);

    creditsY -=
        CREDITS_SCROLL_SPEED * CP_System_GetDt();

    DrawCreditText("CREDITS", centerX, creditsY-100, 180.0f, COL_GREEN);

    CP_Image_Draw(
        digiPenLogo,
        centerX - 220,
        creditsY - 30.0f,
        400.0f,
        120.0f,
        255
    );

    DrawCreditText("All content © 2026 DigiPen Institute of Technology Singapore, All Rights Reserved.",
        centerX,creditsY + 140.0f, 40.0f, COL_WHITE);

    DrawCreditText("Team 4567", centerX, creditsY + 230.0f, 60.0f, COL_WHITE);

    DrawCreditText("TEAM MEMBERS", centerX, creditsY + 330.0f, 100.0f, COL_GREEN);

    DrawCreditText("VANNESSA EDWIN", centerX, creditsY + 410.0f, 60.0f, COL_WHITE);

    DrawCreditText("AUNG MYO THANT", centerX,creditsY + 475.0f, 60.0f, COL_WHITE);

    DrawCreditText("WONG QUN XIU", centerX, creditsY + 540.0f, 60.0f, COL_WHITE);

    DrawCreditText("GISELLE PHOON SI YAN", centerX, creditsY + 605.0f, 60.0f, COL_WHITE);

    DrawCreditText("INSTRUCTORS",centerX, creditsY + 760.0f, 100.0f, COL_GREEN);

    DrawCreditText("Gerald Wong Han Feng", centerX, creditsY + 845.0f, 55.0f, COL_WHITE);

    DrawCreditText("Dr. Soroor Malekmohammadai Faradounbeh", centerX, creditsY + 910.0f, 50.0f, COL_WHITE);

    DrawCreditText("Tommy Tan Chee Wei", centerX, creditsY + 975.0f, 55.0f, COL_WHITE);

    DrawCreditText("PRESIDENT", centerX, creditsY + 1130.0f, 100.0f, COL_GREEN);

    DrawCreditText("Claude COMAIR",centerX, creditsY + 1210.0f, 60.0f, COL_WHITE);


    DrawCreditText("EXECUTIVES", centerX,creditsY + 1360.0f, 100.0f, COL_GREEN);

    DrawCreditText("CHU Jason Yeu Tat", centerX, creditsY + 1440.0f,60.0f, COL_WHITE);

    DrawCreditText("Michael GATS", centerX, creditsY + 1500.0f,60.0f, COL_WHITE);

    DrawCreditText("TAN Chek Ming", centerX, creditsY + 1560.0f,60.0f, COL_WHITE);

    DrawCreditText("Prasanna Kumar GHALI", centerX, creditsY + 1620.0f,60.0f, COL_WHITE);

    DrawCreditText("Mandy WONG", centerX, creditsY + 1680.0f,60.0f, COL_WHITE);

    DrawCreditText("Johnny DEEK", centerX, creditsY + 1740.0f,60.0f, COL_WHITE);

    DrawCreditText("THANK YOU FOR PLAYING", centerX, creditsY + 1900.0f, 150.0f, COL_GREEN);

    /* Restart after all text leaves screen */
    if (creditsY + CREDITS_END_OFFSET < 0.0f)
    {
        creditsY = windowHeight + 50.0f;
    }

    CP_Settings_RectMode(CP_POSITION_CENTER);

    backHover = DrawButton(
        150.0f, 805.0f,
        BACK_WIDTH, BACK_HEIGHT,
        "BACK",
        COL_RED
    );

    /* Custom cursor */
    DrawCursor(creditsCursor, g_cursorX, g_cursorY);

    /* Back to Main Menu */
    if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) && backHover)
    {
        CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
    }
}

/* Free Credits screen resources */
void Credits_Exit(void)
{
    CP_Font_Free(creditsFont);
    CP_Image_Free(creditsCursor);
    CP_Sound_Free(menuMusic);
    menuMusic = NULL;
}