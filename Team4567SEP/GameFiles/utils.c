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
