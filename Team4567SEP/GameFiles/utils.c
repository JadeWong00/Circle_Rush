//---------------------------------------------------------
// file:	utils.c
// author:	Team 4567
// email:	na
//
// brief:	na
//
// Copyright © 2026 DigiPen, All rights reserved.
//---------------------------------------------------------

#include <math.h>
#include "cprocessing.h"
#include "utils.h"
#include "game.h"

int IsAreaClicked(float area_center_x, float area_center_y, float area_width, float area_height, float click_x, float click_y)
{
	float left = area_center_x - area_width / 2.0f;
	float right = area_center_x + area_width / 2.0f;
	float top = area_center_y - area_height / 2.0f;
	float bottom = area_center_y + area_height / 2.0f;

	if (click_x >= left && click_x <= right && click_y >= top && click_y <= bottom)
	{
		return 1;
	}
	return 0;
}

//LOWER OPACITY WHEN HOVERED - write by giselle
/*CP_Color WithAlpha(CP_Color c, int a)
{
    return CP_Color_Create(c.r, c.g, c.b, (unsigned char)a);
}*/

int DrawButton(float x, float y, float width, float height,
    const char* label, CP_Color color)
{
    float mouseX = g_cursorX;
    float mouseY = g_cursorY;

    int hovered = IsAreaClicked(
        x, y, width, height, mouseX, mouseY
    );

    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Settings_TextAlignment(
        CP_TEXT_ALIGN_H_CENTER,
        CP_TEXT_ALIGN_V_MIDDLE
    );

    // Border
    CP_Settings_StrokeWeight(hovered ? 5.0f : 3.0f);
    CP_Settings_Stroke(color);

    // Background
    CP_Settings_Fill(
        hovered ?
        CP_Color_Create(color.r, color.g, color.b, 90) :
        CP_Color_Create(8, 18, 30, 255)
    );

    CP_Graphics_DrawRect(x, y, width, height);

    // Text
    CP_Settings_NoStroke();
    CP_Settings_Fill(hovered ? COL_WHITE : color);
    CP_Settings_TextSize(75.0f);
    CP_Font_DrawText(label, x, y);

    return hovered;
}


int FindClickedCircle(CircleTarget circleArray[], int arraySize, float mouseX, float mouseY)
{
    for (int i = 0; i < arraySize; i++)
    {
        if (circleArray[i].isActive)
        {
            float differenceX =
                mouseX - circleArray[i].positionX;

            float differenceY =
                mouseY - circleArray[i].positionY;

            float distanceSquared =
                differenceX * differenceX +
                differenceY * differenceY;

            float radiusSquared =
                circleArray[i].radius *
                circleArray[i].radius;

            if (distanceSquared <= radiusSquared)
            {
                return i;
            }
        }
    }

    return -1;
}

void DrawCursor(CP_Image cursor, float mouse_x, float mouse_y) {
     CP_Image_Draw(cursor, mouse_x, mouse_y, CP_Image_GetWidth(cursor), CP_Image_GetHeight(cursor), 255);
 }

void LockMouse(int enabled)
{
#ifdef _WIN32
    if (!enabled)
    {
        ClipCursor(NULL);
        return;
    }

    HWND window = GetForegroundWindow();
    RECT rect;

    if (window == NULL || !GetClientRect(window, &rect))
        return;

    POINT topLeft = { rect.left, rect.top };
    POINT bottomRight = { rect.right, rect.bottom };

    if (!ClientToScreen(window, &topLeft) ||
        !ClientToScreen(window, &bottomRight))
        return;

    RECT bounds = {
        topLeft.x, topLeft.y,
        bottomRight.x, bottomRight.y
    };

    ClipCursor(&bounds);
#else
    (void)enabled;
#endif
}

float g_mouseSensitivity = 1.0f;

static float vcX = 0.0f;
static float vcY = 0.0f;
static int   vcInit = 0;

void ResetVirtualCursor(void)
{
    vcInit = 0;
}

void UpdateVirtualCursor(int locked, float* outX, float* outY)
{
    float w = (float)CP_System_GetWindowWidth();
    float h = (float)CP_System_GetWindowHeight();

    if (!locked)
    {
        vcX = CP_Input_GetMouseX();
        vcY = CP_Input_GetMouseY();
        vcInit = 0;               // resync next time we lock
        *outX = vcX;
        *outY = vcY;
        return;
    }

#ifdef _WIN32
    HWND window = GetForegroundWindow();
    RECT rect;

    if (window != NULL && GetClientRect(window, &rect))
    {
        POINT center = { rect.right / 2, rect.bottom / 2 };
        ClientToScreen(window, &center);

        if (!vcInit)
        {
            // start where the real cursor currently is
            vcX = CP_Input_GetMouseX();
            vcY = CP_Input_GetMouseY();
            vcInit = 1;
        }
        else
        {
            POINT p;
            GetCursorPos(&p);
            vcX += (float)(p.x - center.x) * g_mouseSensitivity;
            vcY += (float)(p.y - center.y) * g_mouseSensitivity;
        }

        SetCursorPos(center.x, center.y);   // re-center every frame
    }
    else
    {
        vcX = CP_Input_GetMouseX();
        vcY = CP_Input_GetMouseY();
    }
#else
    vcX = CP_Input_GetMouseX();
    vcY = CP_Input_GetMouseY();
#endif

    vcX = CP_Math_ClampFloat(vcX, 0.0f, w);
    vcY = CP_Math_ClampFloat(vcY, 0.0f, h);

    *outX = vcX;
    *outY = vcY;
}

float g_cursorX = 0.0f;
float g_cursorY = 0.0f;

void UpdateMenuCursor(void)
{
    int focused = CP_System_GetWindowFocus();
    LockMouse(focused);
    UpdateVirtualCursor(focused, &g_cursorX, &g_cursorY);
}
