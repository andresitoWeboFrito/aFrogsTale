#ifndef A_FROGS_TALE_H
#define A_FROGS_TALE_H

/******************************************************************************
 * Includes
 ******************************************************************************/
#include "game.h"	   // idk if including this here is a good idea
#include "main_menu.h" // same with this one
/******************************************************************************
 * Defines
 ******************************************************************************/

/******************************************************************************
 * Enums
 ******************************************************************************/
typedef enum
{
	MainMenu,
	PlayGame,
	MapGenerator,
	NoScreen
} Screens;

/******************************************************************************
 * Structs
 ******************************************************************************/
typedef struct
{
	Screens currentScreen;
	Screens nextScreen;
} AppData;

typedef struct
{
	Texture2D mainMenu;
} ScreenSprites;

/******************************************************************************
 * Functions
 ******************************************************************************/

/* Functions of screens.c */
void runScreen(AppData *data);

/* Functios of main_menu.c*/
void runMainMenu();

#endif // A_FROGS_TALE_H