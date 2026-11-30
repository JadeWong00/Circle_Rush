//---------------------------------------------------------
// file:	levels.h
// author:	Team 4567 - Qun Xiu Wong, Giselle Si Yan Phoon,  Vannessa Edwin, Aung Myo Thant


// email:	qunxiu.wong@digipen.edu	, g.phoon@digipen.edu	, v.edwin@digipen.edu, aung.m@digipen.edu	
//
// brief:	Header file for levels.c
//
// Copyright © 2026 DigiPen, All rights reserved.
//---------------------------------------------------------

#ifndef LEVELS_H
#define LEVELS_H
#define LEVEL_UNLIMITED 6

typedef enum GameMode
{
    MODE_AIM,
    MODE_RUSH,
    MODE_TRICK
} GameMode;

/* Selected mode and level */
extern GameMode selectedMode;
extern int selectedLevel;
extern int unlimitedUnlocked[3];

/* Mode Selection */
void Mode_Selection_Init(void);
void Mode_Selection_Update(void);
void Mode_Selection_Exit(void);

/* Level Selection */
void Level_Selection_Init(void);
void Level_Selection_Update(void);
void Level_Selection_Exit(void);

#endif