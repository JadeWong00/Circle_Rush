//---------------------------------------------------------
// file:	utils.h
// author:	Team 4567
// email:	na
//
// brief:	na
//
// Copyright © 2026 DigiPen, All rights reserved.
//---------------------------------------------------------
//Decalrations

#ifndef UTILS_H
#define UTILS_H

#include "game.h"

int IsAreaClicked(float area_center_x, float area_center_y, float area_width, float area_height, float click_x, float click_y);


int FindClickedCircle(
    CircleTarget circleArray[],
    int arraySize,
    float mouseX,
    float mouseY
);

#endif