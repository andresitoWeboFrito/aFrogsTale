#include "mapGenerator.h"

char **initMap(size_t x, size_t y)
{
	char **map;
	char *line;

	map = (char **)malloc(sizeof(char *) * (y + 1));
	if (map == NULL)
	{
		printf("%sMalloc failed \n%s", TERM_YELLOW, TERM_RESET);
		return NULL;
	}
	else
	{
		for (size_t i = 0; i < y; i++)
		{
			line = (char *)malloc(sizeof(char *) * (x + 1));
			if (line == NULL)
			{
				printf("%sMalloc failed \n%s", TERM_YELLOW, TERM_RESET);
				return NULL;
			}
			else
			{
				map[i] = line;
			}
		}
		map[y + 1] = NULL;
		return map;
	}
}

void addWalls(MapData *mapData)
{
	// add the top row of walls
	for (size_t i = 0; i < mapData->x; i++)
	{
		mapData->map[0][i] = '#';
	}
	mapData->map[0][mapData->x] = '\0';

	// and the middle

	for (size_t j = 1; j < mapData->y - 1; j++)
	{
		for (size_t i = 0; i < mapData->x; i++)
		{
			if (i == 0 || i == mapData->x - 1)
			{
				mapData->map[j][i] = '#';
			}
			else
			{
				mapData->map[j][i] = ' ';
			}
		}
		mapData->map[j][mapData->x] = '\0';
	}

	// add the bottom
	for (size_t i = 0; i < mapData->x; i++)
	{
		mapData->map[mapData->y - 1][i] = '#';
	}
	mapData->map[mapData->y - 1][mapData->x] = '\0';
}

void saveMap(const MapData *mapData, const char *fileName)
{
	FILE *file = fopen(fileName, "w");

	if (file == NULL)
	{
		printf("%sCouldn't create the file with name:%s\n%s", TERM_RED, fileName, TERM_RESET);
		return;
	}

	for (size_t i = 0; i < mapData->y; i++)
	{
		fprintf(file, "%s\n", mapData->map[i]);
	}

	fclose(file);
}