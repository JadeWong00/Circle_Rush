//---------------------------------------------------------
// file:	mainMenu.c
// author:	Team 4567
// email:	na
//
// brief:	na
//
// Copyright © 2026 DigiPen, All rights reserved.
//---------------------------------------------------------


#include <stdio.h>
#include "mainmenu.h"
#include "cprocessing.h"
#include "utils.h"
#include "game.h"

void Main_Menu_Init(void)
{
	

}

void Main_Menu_Update(void)
{

	CP_Engine_SetNextGameState(Game_Init, Game_Update, Game_Exit);
}

void Main_Menu_Exit(void)
{
}