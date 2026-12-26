#include "generator.h"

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
				addItems(&mapData->map[j][i], &mapData->player, &mapData->enemies, &mapData->coins, &mapData->door);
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

void addItems(char *tile, Expectation *player, Expectation *enemies, Expectation *coins, Expectation *door)
{
	// Have a 30% chance of filling the empty tile
	int n = rand() % 10;

	if (n < 3)
	{
		if (!expectationFulfilled(player))
		{
			*tile = 'P';
			player->currently++;
		}
		else if (!expectationFulfilled(door))
		{
			*tile = 'D';
			door->currently++;
		}
		else if (!expectationFulfilled(enemies))
		{
			*tile = 'E';
			enemies->currently++;
		}
		else if (!expectationFulfilled(coins))
		{
			// TODO: think if this could be an else so that we have extra coins?
			*tile = 'C';
			coins->currently++;
		}
		else
		{
			*tile = ' ';
		}
	}
	else
	{
		*tile = ' ';
	}
}

bool expectationFulfilled(const Expectation *expect)
{
	if (expect->currently == expect->expected)
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool askForUnsignedInt(char *cue, unsigned int *n)
{
	char *line = NULL;
	size_t lineSize = 0;

	printf("%s", cue);
	if (getline(&line, &lineSize, stdin) == -1)
	{
		// reading line failed
		free(line);
		return false;
	}

	// check if the number is positive
	size_t i = 0;
	while (line[i] && line[i] != '-')
	{
		i++;
	}
	if (line[i] == '-')
	{
		// number is negative
		free(line);
		return (false);
	}
	*n = atoi(line);
	free(line);
	if (*n > 0)
	{
		return true;
	}
	else
	{
		return false;
	}
}
