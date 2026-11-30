//---------------------------------------------------------
// file:	utils.h
// author:	Team 4567 - Qun Xiu Wong, Giselle Si Yan Phoon,  Vannessa Edwin, Aung Myo Thant


// email:	qunxiu.wong@digipen.edu	, g.phoon@digipen.edu	, v.edwin@digipen.edu, aung.m@digipen.edu	
// brief:	Header file for utils.c
//
// Copyright © 2026 DigiPen, All rights reserved.
//---------------------------------------------------------
//Declarations

#ifndef UTILS_H
#define UTILS_H

#include "game.h"
#include <windows.h>

extern CP_Sound menuMusic;

int IsAreaClicked(float area_center_x, float area_center_y, float area_width, float area_height, float click_x, float click_y);

int FindClickedCircle(CircleTarget circleArray[], int arraySize, float mouseX, float mouseY);

// draws cursor image at the x,y mouse coordinates passed to the function.
void DrawCursor(CP_Image cursor, float mouse_x, float mouse_y);

int DrawButton(float x, float y, float width, float height,
    const char* label, CP_Color color);

void LockMouse(int enabled);

extern float g_cursorX;
extern float g_cursorY;
void UpdateMenuCursor(void);   // call once at the top of every menu Update
extern float g_mouseSensitivity;
void ResetVirtualCursor(void);
void UpdateVirtualCursor(int locked, float* outX, float* outY);


typedef enum
{
    CONFIRM_WAITING,
    CONFIRM_YES,
    CONFIRM_NO
} ConfirmationResult;
int DrawHowToPlay(CP_Image instructions);
ConfirmationResult DrawConfirmation(const char* message);

// --- THEME COLOURS ---
#define COL_BG CP_Color_Create(15, 22, 32, 255)
#define COL_WHITE CP_Color_Create(255, 255, 255, 255)
#define COL_RED CP_Color_Create(230, 40, 40, 255)
#define COL_YELLOW CP_Color_Create(255, 190, 60, 255)
#define COL_GREEN CP_Color_Create(124, 224, 63, 255)
#define COL_PURPLE CP_Color_Create(180, 120, 255, 255)

#endif