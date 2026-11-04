//---------------------------------------------------------
// file:	mainMenu.c
// author:	Team 4567
// email:	na
//
// brief:	Main menu with the game title and Play / Exit buttons.
//
// Copyright © 2026 DigiPen, All rights reserved.
//---------------------------------------------------------

#include "cprocessing.h"
#include "mainmenu.h"
#include "game.h"
#include "utils.h"
#include "levels.h"

// --- BUTTON LAYOUT ---
#define BUTTON_WIDTH 320.0f
#define BUTTON_HEIGHT 110.0f
#define BUTTON_GAP 60.0f

#define GAME_TITLE "CIRCLE RUSH" 

CP_Font myFont;
CP_Image cursor_default;

// -----------------------------------------------------------------------

//LOWER OPACITY WHEN HOVERED
CP_Color WithAlpha(CP_Color c, int a) 
{
	return CP_Color_Create(c.r, c.g, c.b, (unsigned char)a);
}
// -----------------------------------------------------------------------

void Main_Menu_Init(void)
{
	myFont = CP_Font_Load("Assets/TT Lakes Neue Trial Compressed DemiBold.ttf");
	cursor_default = CP_Image_Load("Assets/curDefault.bmp");
	CP_Settings_ImageMode(CP_POSITION_CORNER);
	CP_System_ShowCursor(0);
	
}

void Main_Menu_Update(void)
{
	float w = (float)CP_System_GetWindowWidth();
	float h = (float)CP_System_GetWindowHeight();

	float mouse_x = CP_Input_GetMouseX();
	float mouse_y = CP_Input_GetMouseY();

	float center_x = w / 2.0f;
	float play_x = center_x;
	float play_y = h * 0.50f;
	float exit_x = center_x;
	float exit_y = play_y + BUTTON_HEIGHT + BUTTON_GAP;

	int play_hover;
	int exit_hover;

	CP_Graphics_ClearBackground(COL_BG);

	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Font_Set(myFont);
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);

	// --- GAME TITLE ---
	CP_Settings_NoStroke();
	CP_Settings_Fill(COL_GREEN);
	CP_Settings_TextSize(h * 0.16f);
	CP_Font_DrawText(GAME_TITLE, center_x, h * 0.24f);

	// --- BUTTONS ---

	play_hover = DrawButton(play_x, play_y, BUTTON_WIDTH, BUTTON_HEIGHT, "PLAY", COL_GREEN);
	exit_hover = DrawButton(exit_x, exit_y, BUTTON_WIDTH, BUTTON_HEIGHT, "EXIT", COL_RED);

	// --- CURSOR ---
	DrawCursor(cursor_default);

	// --- INPUT HANDLE ---
	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT))
	{
		if (play_hover)
		{
			CP_Engine_SetNextGameState(Mode_Selection_Init, Mode_Selection_Update, Mode_Selection_Exit);
		}
		else if (exit_hover)
		{
			CP_Engine_Terminate();
		}
	}
}

void Main_Menu_Exit(void)
{
	CP_Font_Free(myFont);
	CP_Image_Free(cursor_default);
}