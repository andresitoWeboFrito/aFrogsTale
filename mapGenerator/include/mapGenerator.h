#ifndef MAP_GENERATOR_H
#define MAP_GENERATOR_H

/* includes */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// escape codes for printf
#define TERM_GREEN "\033[32m"
#define TERM_RED "\033[31m"
#define TERM_YELLOW "\033[33m"
#define TERM_RESET "\033[0m"

/* structs */
typedef struct
{
	size_t expected;
	size_t currently;
} Expectation;

typedef struct
{
	size_t x;
	size_t y;
	char **map;
	Expectation player;
	Expectation enemies;
	Expectation coins;
	Expectation door;
} MapData;

/* utils.c */
char **initMap(size_t x, size_t y);
void addWalls(MapData *mapData);
void saveMap(const MapData *mapData, const char *fileName);
void addItems(char *tile, Expectation *player, Expectation *enemies, Expectation *coins, Expectation *door);
bool expectationFulfilled(const Expectation *expect);

#endif // MAP_GENERATOR_H