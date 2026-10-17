//---------------------------------------------------------
// file:	game.h
// author:	Team 4567
// email:	na
//
// brief:	na
//
// Copyright © 2026 DigiPen, All rights reserved.
//---------------------------------------------------------
#ifndef GAME_H
#define GAME_H

#include "cprocessing.h"

typedef struct
{
	int points;
	int hearts;
	float timeRemaining;
} Player;

void Game_Init(void);
void Game_Update(void);
void Game_Exit(void);

typedef enum CircleType
{
    CIRCLE_NORMAL,
    CIRCLE_TIME_BUFF,
    CIRCLE_DOUBLE_POINTS,
    CIRCLE_EXTRA_HEART,
    CIRCLE_DARKNESS,
    CIRCLE_INVERTED_MOUSE
} CircleType;

typedef struct CircleTarget
{
    float positionX;
    float positionY;
    float radius;

    int pointValue;
    CP_Color color;
    int isActive;

    CircleType type;
} CircleTarget;
#endif