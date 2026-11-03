//---------------------------------------------------------
// file:	levels.h
// author:	Team 4567
// email:	na
//
// brief:	na
//
// Copyright © 2026 DigiPen, All rights reserved.
//---------------------------------------------------------

#ifndef LEVELS_H
#define LEVELS_H

typedef enum GameMode
{
    MODE_AIM,
    MODE_RUSH,
    MODE_TRICK
} GameMode;

/* Current selected mode and level */
extern GameMode selectedMode;
extern int selectedLevel;

/* Mode selection screen */
void Mode_Selection_Init(void);
void Mode_Selection_Update(void);
void Mode_Selection_Exit(void);

/* Level selection screen */
void Level_Selection_Init(void);
void Level_Selection_Update(void);
void Level_Selection_Exit(void);

#endif