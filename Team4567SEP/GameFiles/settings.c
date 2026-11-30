//---------------------------------------------------------
// file:	settings.c
// author:	Team 4567 - Qun Xiu Wong, Giselle Si Yan Phoon,  Vannessa Edwin, Aung Myo Thant


// email:	qunxiu.wong@digipen.edu	, g.phoon@digipen.edu	, v.edwin@digipen.edu, aung.m@digipen.edu	
// brief:	Settings page with a slider for mouse sensitivity.
//
// Copyright © 2026 DigiPen, All rights reserved.
//---------------------------------------------------------
#include <stdio.h>
#include <math.h>
#include "cprocessing.h"
#include "settings.h"
#include "mainMenu.h"
#include "utils.h"

// --- SLIDER SETTINGS ---
#define SENS_MIN        0.25f
#define SENS_MAX        3.0f
#define SENS_STEP       0.05f
#define SENS_DEFAULT    1.0f

#define SLIDER_WIDTH    700.0f
#define SLIDER_HEIGHT   16.0f
#define HANDLE_SIZE     44.0f

static CP_Font settingsFont;
static CP_Image settingsCursor;
static CP_Sound settingsSFX;
static int draggingSlider = 0;

void Settings_Init(void)
{
	settingsFont = CP_Font_Load("Assets/TT Lakes Neue Trial Compressed DemiBold.ttf");
	settingsCursor = CP_Image_Load("Assets/curDefault.bmp");
	settingsSFX = CP_Sound_Load("Assets/buttonSFX.mp3");
	CP_Settings_ImageMode(CP_POSITION_CORNER);
	CP_System_ShowCursor(0);
	draggingSlider = 0;
}

void SettingsDrawSlider(float centerX, float sliderY)
{
	float mx = g_cursorX;
	float my = g_cursorY;
	float sliderLeft = centerX - SLIDER_WIDTH / 2.0f;
	char text[64];

	// start dragging
	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) &&
		IsAreaClicked(centerX, sliderY, SLIDER_WIDTH + HANDLE_SIZE, HANDLE_SIZE * 1.5f, mx, my))
	{
		draggingSlider = 1;
	}

	// stop dragging
	if (!CP_Input_MouseDown(MOUSE_BUTTON_LEFT))
	{
		draggingSlider = 0;
	}

	if (draggingSlider)
	{
		float dragT = CP_Math_ClampFloat((mx - sliderLeft) / SLIDER_WIDTH, 0.0f, 1.0f);
		float value = SENS_MIN + dragT * (SENS_MAX - SENS_MIN);
		value = roundf(value / SENS_STEP) * SENS_STEP;
		g_mouseSensitivity = CP_Math_ClampFloat(value, SENS_MIN, SENS_MAX);
	}

	float t = (g_mouseSensitivity - SENS_MIN) / (SENS_MAX - SENS_MIN);
	float fillWidth = t * SLIDER_WIDTH;
	float handleX = sliderLeft + fillWidth;

	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);
	CP_Settings_NoStroke();

	CP_Settings_Fill(COL_WHITE);
	CP_Settings_TextSize(80.0f);
	snprintf(text, sizeof(text), "MOUSE SENSITIVITY: %.2fx", g_mouseSensitivity);
	CP_Font_DrawText(text, centerX, sliderY - 90.0f);

	CP_Settings_Fill(CP_Color_Create(40, 60, 80, 255));
	CP_Graphics_DrawRect(centerX, sliderY, SLIDER_WIDTH, SLIDER_HEIGHT);
	CP_Settings_Fill(COL_GREEN);
	CP_Graphics_DrawRect(sliderLeft + fillWidth / 2.0f, sliderY, fillWidth, SLIDER_HEIGHT);

	// handle
	CP_Settings_Fill(draggingSlider ? COL_WHITE : COL_GREEN);
	CP_Graphics_DrawCircle(handleX, sliderY, HANDLE_SIZE);

	// min / max labels
	CP_Settings_Fill(COL_WHITE);
	CP_Settings_TextSize(45.0f);
	snprintf(text, sizeof(text), "%.2fx", SENS_MIN);
	CP_Font_DrawText(text, sliderLeft, sliderY + 55.0f);
	snprintf(text, sizeof(text), "%.2fx", SENS_MAX);
	CP_Font_DrawText(text, sliderLeft + SLIDER_WIDTH, sliderY + 55.0f);
}

void Settings_Update(void)
{
	UpdateMenuCursor();

	float w = (float)CP_System_GetWindowWidth();
	float h = (float)CP_System_GetWindowHeight();
	float centerX = w / 2.0f;

	float mx = g_cursorX;
	float my = g_cursorY;

	float sliderY = 450.0f;
	float resetY = 620.0f;
	float backY = 760.0f;

	CP_Graphics_ClearBackground(COL_BG);

	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Font_Set(settingsFont);
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);

	// title
	CP_Settings_NoStroke();
	CP_Settings_Fill(COL_GREEN);
	CP_Settings_TextSize(h * 0.14f);
	CP_Font_DrawText("SETTINGS", centerX, h * 0.18f);

	// slider
	SettingsDrawSlider(centerX, sliderY);

	// buttons
	int resetHover = DrawButton(centerX, resetY, 420.0f, 100.0f, "RESET", COL_YELLOW);
	int backHover = DrawButton(centerX, backY, 420.0f, 100.0f, "BACK", COL_RED);

	DrawCursor(settingsCursor, mx, my);

	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) && !draggingSlider)
	{
		if (resetHover)
		{
			CP_Sound_Play(settingsSFX);
			g_mouseSensitivity = SENS_DEFAULT;
		}
		else if (backHover)
		{
			CP_Sound_Play(settingsSFX);
			CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
		}
	}

	if (CP_Input_KeyTriggered(KEY_ESCAPE))
	{
		CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
	}
}

void Settings_Exit(void)
{
	CP_Font_Free(settingsFont);
	CP_Image_Free(settingsCursor);
	//CP_Sound_Free(settingsSFX);
}