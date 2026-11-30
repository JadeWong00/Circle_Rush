//---------------------------------------------------------
// file:	game.h
// author:	Team 4567 - Qun Xiu Wong, Giselle Si Yan Phoon,  Vannessa Edwin, Aung Myo Thant


// email:	qunxiu.wong@digipen.edu	, g.phoon@digipen.edu	, v.edwin@digipen.edu, aung.m@digipen.edu	
//
// brief:	Header files for game.c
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


typedef enum CircleCategory
{
    CATEGORY_NORMAL,
    CATEGORY_PENALTY,
    CATEGORY_BONUS,
    CATEGORY_DEBUFF
} CircleCategory;
typedef enum CircleType
{
    CIRCLE_NORMAL,
    CIRCLE_LOSE_POINTS,
    CIRCLE_LOSE_HEART,
    CIRCLE_LOSE_TIME,
    CIRCLE_DOUBLE_POINTS,
    CIRCLE_DARKNESS,
    CIRCLE_INVERTED_MOUSE,
    CIRCLE_COLOURBLIND,
    CIRCLE_TYPE_COUNT //always keep last
} CircleType;

typedef struct CircleTarget
{
    float positionX;
    float positionY;
    float radius;
    float timeRemaining;
    int pointValue;
    int isActive;

    CircleCategory category;
    CircleType type;

} CircleTarget;

typedef enum GameStatus
{
    GAME_PLAYING,
    GAME_WIN,
    GAME_LOSE,
    GAME_PAUSED
} GameStatus;

typedef struct {
    float timeRemaining;
    CircleType type;
}TimedEffect;


#endif