#ifndef GENERATOR_H
#define GENERATOR_H

/******************************************************************************
 * Includes
 ******************************************************************************/
#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>
#include <sys/stat.h>

/******************************************************************************
 * Defines
 ******************************************************************************/

/******************************************************************************
 * Enums
 ******************************************************************************/
typedef enum
{
	Width,
	Height,
	Path,
	None
} InputBox;

/******************************************************************************
 * Structs
 ******************************************************************************/
typedef struct
{
	size_t expected;
	size_t currently;
} Expectation;

typedef struct
{
	unsigned int x;
	unsigned int y;
	char **map;
	Expectation player;
	Expectation enemies;
	Expectation coins;
	Expectation door;
} MapData;

typedef struct 
{
	char width[25];
	char heigth[25];
	InputBox activeBox;
} InputData;

/******************************************************************************
 * Functions
 ******************************************************************************/
/* Functios of generator.c */
void runGenerator(AppData *data);
void drawGenerator(char *sizeInput, bool *editSizeInput);
bool loadGeneratorSprites();
bool generateMap();
void cleanGenerator();

/* Functinos of generator_utils.c */
/* utils.c */
char **initMap(size_t x, size_t y);
void fillMap(MapData *mapData);
bool saveMap(const MapData *mapData, const char *fileName);
void addItems(char *tile, Expectation *player, Expectation *enemies, Expectation *coins, Expectation *door);
bool expectationFulfilled(const Expectation *expect);
bool askForUnsignedInt(char *cue, unsigned int *n);
char askForChar(char *cue);
void setExpectations(MapData *mapData, unsigned int difficulty);

#endif // GENERATOR_H