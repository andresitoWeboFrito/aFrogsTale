#ifndef COMMON_H
#define COMMON_H

/******************************************************************************
 * Includes
 ******************************************************************************/

/******************************************************************************
 * Defines
 ******************************************************************************/
#define FONT_SIZE 20
#define BIG_FONT_SIZE 40
#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 720
#define GAME_SPEED 60


// escape codes for printf
#define TERM_GREEN "\033[32m"
#define TERM_RED "\033[31m"
#define TERM_YELLOW "\033[33m"
#define TERM_RESET "\033[0m"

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
	char *mapPath;
	// map Path?
} AppData;


/******************************************************************************
 * Functions
 ******************************************************************************/

 /* Common helpers */
 void freeMap(char **map);

#endif // COMMON_H