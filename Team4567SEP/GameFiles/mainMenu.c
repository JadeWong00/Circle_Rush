    //---------------------------------------------------------
    // file:	mainMenu.c
    // author:	Team 4567 - Qun Xiu Wong, Giselle Si Yan Phoon,  Vannessa Edwin, Aung Myo Thant


    // email:	qunxiu.wong@digipen.edu	, g.phoon@digipen.edu	, v.edwin@digipen.edu, aung.m@digipen.edu	
    // brief:	Main menu with the game title and Play / Exit buttons.
    //
    // Copyright © 2026 DigiPen, All rights reserved.
    //---------------------------------------------------------
    #include <stdio.h>
    #include "cprocessing.h"
    #include "mainMenu.h"
    #include "game.h"
    #include "utils.h"
    #include "levels.h"
    #include "credits.h"
    #include "settings.h"

    // --- BUTTON LAYOUT ---
#define BUTTON_WIDTH 320.0f
#define BUTTON_HEIGHT 110.0f
#define BUTTON_GAP 60.0f
#define BUTTON_ROW_GAP 30.0f


    #define GAME_TITLE "CIRCLE RUSH" 
    static int exitConfirmation = 0;
    static CP_Image howTo;
    static int howToActive = 0;
    static CP_Font myFont;
    static CP_Image cursorDefault;
    static CP_Sound buttonSFX;

    // -----------------------------------------------------------------------

    void Main_Menu_Init(void)
    {
        exitConfirmation = 0;
        howToActive = 0;

        myFont = CP_Font_Load("Assets/TT Lakes Neue Trial Compressed DemiBold.ttf");
        cursorDefault = CP_Image_Load("Assets/curDefault.bmp");
        howTo = CP_Image_Load("Assets/instructions.png");
        buttonSFX = CP_Sound_Load("Assets/buttonSFX.mp3");

        CP_Settings_ImageMode(CP_POSITION_CORNER);
        CP_System_ShowCursor(0);

        if (menuMusic == NULL)
        {
            menuMusic = CP_Sound_LoadMusic("Assets/menuMusic.wav");
            CP_Sound_PlayAdvanced(
                menuMusic, 0.2f, 1.0f, TRUE, CP_SOUND_GROUP_MUSIC
            );
        }
    }
    void Main_Menu_Update(void)
    {
        UpdateMenuCursor();

        float w = (float)CP_System_GetWindowWidth();
        float h = (float)CP_System_GetWindowHeight();

        float mouse_x = g_cursorX;
        float mouse_y = g_cursorY;

        float center_x = w / 2.0f;

        float columnOffset = (BUTTON_WIDTH + BUTTON_GAP) / 2.0f;
        float rowOffset = BUTTON_HEIGHT + BUTTON_ROW_GAP;

        float left_x = center_x - columnOffset;
        float right_x = center_x + columnOffset;

        float play_x = left_x;
        float play_y = 350.0f;

        float howto_x = right_x;
        float howto_y = play_y;

        float sens_x = left_x;
        float sens_y = play_y + rowOffset;

        float credits_x = right_x;
        float credits_y = sens_y;

        float exit_x = center_x;
        float exit_y = sens_y + rowOffset;

        int play_hover;
        int settings_hover;
        int credits_hover;
        int exit_hover;
        int howtoHover;

        CP_Graphics_ClearBackground(COL_BG);

        CP_Settings_RectMode(CP_POSITION_CENTER);
        CP_Font_Set(myFont);
        CP_Settings_TextAlignment(
            CP_TEXT_ALIGN_H_CENTER,
            CP_TEXT_ALIGN_V_MIDDLE
        );

        //INSTRUCTIONS SCREEN
        if (howToActive)
        {
            if (DrawHowToPlay(howTo))
            {
                CP_Sound_Play(buttonSFX);
                howToActive = 0;
            }

            DrawCursor(cursorDefault, mouse_x, mouse_y);
            return;
        }

        //GAME TITLE
        CP_Settings_NoStroke();
        CP_Settings_Fill(COL_GREEN);
        CP_Settings_TextSize(h * 0.16f);
        CP_Font_DrawText(GAME_TITLE, center_x, h * 0.24f);

        //BUTTONS
        play_hover = DrawButton(
            play_x, play_y, BUTTON_WIDTH, BUTTON_HEIGHT,
            "PLAY", COL_GREEN
        );

        howtoHover = DrawButton(
            howto_x, howto_y, BUTTON_WIDTH, BUTTON_HEIGHT,
            "HOW TO PLAY", COL_GREEN
        );

        settings_hover = DrawButton(
            sens_x, sens_y, BUTTON_WIDTH, BUTTON_HEIGHT,
            "SETTINGS", COL_GREEN
        );

        credits_hover = DrawButton(
            credits_x, credits_y, BUTTON_WIDTH, BUTTON_HEIGHT,
            "CREDITS", COL_GREEN
        );

        exit_hover = DrawButton(
            exit_x, exit_y, BUTTON_WIDTH, BUTTON_HEIGHT,
            "EXIT", COL_RED
        );

        //CONFIRMATION WINDOW
        if (exitConfirmation)
        {
            ConfirmationResult result =
                DrawConfirmation("Exit the game?");

            DrawCursor(cursorDefault, mouse_x, mouse_y);

            if (result == CONFIRM_YES)
            {
                if (menuMusic != NULL)
                {
                    CP_Sound_StopGroup(CP_SOUND_GROUP_MUSIC);
                    CP_Sound_Free(menuMusic);
                    menuMusic = NULL;
                }

                if (buttonSFX != NULL)
                {
                    CP_Sound_Free(buttonSFX);
                    buttonSFX = NULL;
                }

                CP_Engine_Terminate();
            }
            else if (result == CONFIRM_NO)
            {
                CP_Sound_Play(buttonSFX);
                exitConfirmation = 0;
            }

            return;
        }

        //CURSOR
        DrawCursor(cursorDefault, mouse_x, mouse_y);

        // INPU
        if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT))
        {
            if (play_hover)
            {
                CP_Sound_Play(buttonSFX);

                CP_Engine_SetNextGameState(
                    Mode_Selection_Init,
                    Mode_Selection_Update,
                    Mode_Selection_Exit
                );
            }
            else if (settings_hover)
            {
                CP_Sound_Play(buttonSFX);

                CP_Engine_SetNextGameState(
                    Settings_Init,
                    Settings_Update,
                    Settings_Exit
                );
            }
            else if (credits_hover)
            {
                CP_Sound_Play(buttonSFX);

                CP_Engine_SetNextGameState(
                    Credits_Init,
                    Credits_Update,
                    Credits_Exit
                );
            }
            else if (exit_hover)
            {
                CP_Sound_Play(buttonSFX);
                exitConfirmation = 1;
            }
            else if (howtoHover)
            {
                CP_Sound_Play(buttonSFX);
                howToActive = 1;
            }
        }
    }

    void Main_Menu_Exit(void)
    {
        LockMouse(0);

        CP_Font_Free(myFont);
        CP_Image_Free(cursorDefault);
        CP_Image_Free(howTo);
    }