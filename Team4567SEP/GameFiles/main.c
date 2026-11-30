//---------------------------------------------------------
// file:	main.c
// author:	Team 4567 - Qun Xiu Wong, Giselle Si Yan Phoon,  Vannessa Edwin, Aung Myo Thant


// email:	qunxiu.wong@digipen.edu	, g.phoon@digipen.edu	, v.edwin@digipen.edu, aung.m@digipen.edu	
// brief:	Main File to run program
//
// Copyright © 2026 DigiPen, All rights reserved.
//---------------------------------------------------------


#include "cprocessing.h"
#include "mainmenu.h"
#include "utils.h"


#define LOGO_DURATION 3.0f
#define FADE_IN_DURATION 1.0f
#define FADE_OUT_DURATION 1.0f

static CP_Image logo;
static CP_Image teamLogo;
static float logoTimer;
static CP_Font logoFont;

static int currentLogo;

/* Initialize logo screen */
static void Logo_Init(void)
{
	logo = CP_Image_Load("Assets/DigiPen_Singapore_WEB_WHITE.png");
	teamLogo = CP_Image_Load("Assets/Logo.png");

	logoFont = CP_Font_Load("Assets/TT Lakes Neue Trial Compressed DemiBold.ttf");

	logoTimer = 0.0f;
	currentLogo = 0;

	CP_System_ShowCursor(0);
	CP_Settings_ImageMode(CP_POSITION_CENTER);
}

/* Display logo before Main Menu */

static void Logo_Update(void)
{
	float centerX = CP_System_GetWindowWidth() / 2.0f;
	float centerY = CP_System_GetWindowHeight() / 2.0f;

	CP_Image activeLogo;

	float logoWidth;
	float logoHeight;
	float maxWidth;
	float maxHeight;

	float scale = 1.0f;
	float alpha = 255.0f;

	if (currentLogo == 0)
	{
		activeLogo = logo;

		maxWidth = 700.0f;
		maxHeight = 400.0f;
	}
	else
	{
		activeLogo = teamLogo;

		maxWidth = 800.0f;
		maxHeight = 600.0f;
	}

	logoWidth = (float)CP_Image_GetWidth(activeLogo);
	logoHeight = (float)CP_Image_GetHeight(activeLogo);

	/* Keep the original logo proportions */
	if (logoWidth > maxWidth)
	{
		scale = maxWidth / logoWidth;
	}

	if (logoHeight * scale > maxHeight)
	{
		scale = maxHeight / logoHeight;
	}

	/* Update the timer */
	logoTimer += CP_System_GetDt();

	/* Fade in */
	if (logoTimer < FADE_IN_DURATION)
	{
		alpha = (logoTimer / FADE_IN_DURATION) * 255.0f;
	}
	/* Fade out */
	else if (logoTimer > LOGO_DURATION - FADE_OUT_DURATION)
	{
		alpha = ((LOGO_DURATION - logoTimer)
			/ FADE_OUT_DURATION) * 255.0f;
	}

	/* Keep opacity within valid range */
	alpha = CP_Math_ClampFloat(alpha, 0.0f, 255.0f);

	/* Black background */
	if (currentLogo == 0)
	{
		CP_Graphics_ClearBackground(
			CP_Color_Create(0, 0, 0, 255)
		);
	}
	else
	{
		CP_Graphics_ClearBackground(
			CP_Color_Create(3, 8, 18, 255)
		);
	}

	/* Draw logo with changing opacity */
	CP_Image_Draw(
		activeLogo,
		centerX,
		centerY,
		logoWidth * scale,
		logoHeight * scale,
		(int)alpha
	);

	/* Copyright text below logo */
	CP_Font_Set(logoFont);

	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER,CP_TEXT_ALIGN_V_MIDDLE
	);

	CP_Settings_NoStroke();
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, (unsigned char)alpha));
	CP_Settings_TextSize(45.0f);

	CP_Font_DrawText(
		"All content © 2026 DigiPen Institute of Technology Singapore. All Rights Reserved.",
		centerX, centerY + 320.0f
	);

	/* Go to Main Menu after animation */
	if (logoTimer >= LOGO_DURATION)
	{
		if (currentLogo == 0)
		{
			currentLogo = 1;
			logoTimer = 0.0f;
		}
		else
		{
			CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
		};
	}
}

/* Free logo resources */
static void Logo_Exit(void)
{
	CP_Image_Free(logo);
	CP_Image_Free(teamLogo);
	CP_Font_Free(logoFont);
	menuMusic = CP_Sound_LoadMusic("Assets/menuMusic.wav");
	CP_Sound_PlayAdvanced(menuMusic, 0.2f, 1.0f, TRUE, CP_SOUND_GROUP_MUSIC);
}

/* Main entry point */
int main(void)
{
	CP_System_SetWindowSize(1600, 900);

	CP_Engine_SetNextGameState(Logo_Init,Logo_Update,Logo_Exit);

	CP_Engine_Run(0);

	return 0;
}