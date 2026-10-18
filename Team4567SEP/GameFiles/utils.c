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
 int FindClickedCircle(
    CircleTarget circleArray[],
    int arraySize,
    float mouseX,
    float mouseY
)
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

 void DrawCursor(CP_Image cursor) {
     CP_Image_Draw(cursor, CP_Input_GetMouseX(), CP_Input_GetMouseY(), CP_Image_GetWidth(cursor) / 2.0, CP_Image_GetHeight(cursor) / 2.0, 255);
 }
