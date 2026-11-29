//---------------------------------------------------------
// file:	mainMenu.c
// author:	Team 4567
// email:	na
//
// brief:	Main menu with the game title and Play / Exit buttons.
//
// Copyright © 2026 DigiPen, All rights reserved.
//---------------------------------------------------------
#include <stdio.h>
#include "cprocessing.h"
#include "mainMenu.h"
#include "game.h"
#include "utils.h"
#include "levels.h"
#include "credits.h"
#include "settings.h"

// --- BUTTON LAYOUT ---
#define BUTTON_WIDTH 320.0f
#define BUTTON_HEIGHT 110.0f
#define BUTTON_GAP 60.0f

#define GAME_TITLE "CIRCLE RUSH" 

CP_Font myFont;
CP_Image cursorDefault, howTo;
CP_Sound buttonSFX;
int howToActive = 0;

// -----------------------------------------------------------------------

void Main_Menu_Init(void)
{
	myFont = CP_Font_Load("Assets/TT Lakes Neue Trial Compressed DemiBold.ttf");
	cursorDefault = CP_Image_Load("Assets/curDefault.bmp");
	howTo = CP_Image_Load("Assets/instructions.png");
	buttonSFX = CP_Sound_Load("Assets/buttonSFX.mp3");

	CP_Settings_ImageMode(CP_POSITION_CORNER);
	CP_System_ShowCursor(0);

	if (menuMusic == NULL)
	{
		menuMusic = CP_Sound_LoadMusic("Assets/menuMusic.wav");
		CP_Sound_PlayAdvanced(menuMusic, 0.2f, 1.0f, TRUE, CP_SOUND_GROUP_MUSIC);
	};

	howToActive = 0;
}

void Main_Menu_Update(void)
{

	UpdateMenuCursor();
	//LockMouse(CP_System_GetWindowFocus());
	float w = (float)CP_System_GetWindowWidth();
	float h = (float)CP_System_GetWindowHeight();

	float mouse_x = g_cursorX;
	float mouse_y = g_cursorY;

	float center_x = w / 2.0f;
	float play_x = center_x;
	float play_y = 350.0f;
	float sens_x = center_x;
	float sens_y = 490.0f;
	float credits_x = center_x;
	float credits_y = 630.0f;
	float exit_x = center_x;
	float exit_y = 770.0f;
	

	int play_hover;
	int settings_hover;
	int credits_hover;
	int exit_hover;
	int howtoHover, doneHover = 0;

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
	settings_hover = DrawButton(sens_x, sens_y, BUTTON_WIDTH, BUTTON_HEIGHT, "SETTINGS", COL_GREEN);
	credits_hover = DrawButton(credits_x, credits_y, BUTTON_WIDTH, BUTTON_HEIGHT, "CREDITS",COL_GREEN);
	exit_hover = DrawButton(exit_x, exit_y, BUTTON_WIDTH, BUTTON_HEIGHT, "EXIT", COL_RED);
	howtoHover = DrawButton((float)CP_System_GetWindowWidth() - 200.0f, 805.0f,
		1.5 * 220.0f, 80.0f,
		"HOW TO PLAY",
		COL_GREEN
	);


	if (howToActive)
	{
		CP_Image_Draw(howTo, 0.0f, 0.0f, (float)CP_Image_GetWidth(howTo), (float)CP_Image_GetHeight(howTo), 255);

		doneHover = DrawButton(CP_System_GetWindowWidth() / 2.0f, 805.0f, 220.0f, 80.0f, "GOT IT", COL_GREEN);

		if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) && doneHover)
		{
			CP_Sound_Play(buttonSFX);
			howToActive = 0;
		};
	};

	// --- CURSOR ---
	DrawCursor(cursorDefault, mouse_x, mouse_y);

	// --- INPUT HANDLE ---
	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT))
	{
		if (play_hover)
		{
			CP_Sound_Play(buttonSFX);
			CP_Engine_SetNextGameState(Mode_Selection_Init, Mode_Selection_Update, Mode_Selection_Exit);
		}
		else if (howtoHover)
		{
			CP_Sound_Play(buttonSFX);
			howToActive = 1;
		}
		else if (settings_hover)
		{
			CP_Sound_Play(buttonSFX);
			CP_Engine_SetNextGameState(Settings_Init, Settings_Update, Settings_Exit);
		}
		else if (credits_hover)
		{
			CP_Sound_Play(buttonSFX);
			CP_Engine_SetNextGameState(Credits_Init,Credits_Update,Credits_Exit);
		}
		else if (exit_hover && !doneHover && !howToActive)
		{
			if (menuMusic != NULL)
			{
				CP_Sound_StopGroup(CP_SOUND_GROUP_MUSIC);
				CP_Sound_Free(menuMusic);
				menuMusic = NULL;
			}

			CP_Engine_Terminate();
		}
	}

}

void Main_Menu_Exit(void)
{
	LockMouse(0);
	CP_Font_Free(myFont);
	CP_Sound_Free(buttonSFX);
	
	CP_Image_Free(cursorDefault);
	CP_Image_Free(howTo);
}