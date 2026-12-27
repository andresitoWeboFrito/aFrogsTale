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
		map[y] = NULL;
		return map;
	}
}

void fillMap(MapData *mapData)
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

bool saveMap(const MapData *mapData, const char *fileName)
{
	// try to make the maps/generated folder
	if (mkdir("maps/generated", 0755) == -1 && errno != EEXIST)
	{
		printf("%sCouldn't create the maps/generated folder%s", TERM_RED, TERM_RESET);
		return false;
	}

	FILE *file = fopen(fileName, "w");

	if (file == NULL)
	{
		printf("%sCouldn't create the file with name:%s\n%s", TERM_RED, fileName, TERM_RESET);
		return false;
	}

	for (size_t i = 0; i < mapData->y; i++)
	{
		fprintf(file, "%s\n", mapData->map[i]);
	}

	fclose(file);
	return true;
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
	int wholeN = 0;

	printf("%s", cue);
	if (getline(&line, &lineSize, stdin) == -1)
	{
		// reading line failed
		free(line);
		return false;
	}
	wholeN = atoi(line);
	free(line);
	if (wholeN >= 0)
	{
		*n = (unsigned int) wholeN;
		return true;
	}
	else
	{
		return false;
	}
}

char askForChar(char *cue)
{
	char *line = NULL;
	char ret;
	size_t lineSize = 0;

	printf("%s", cue);
	if (getline(&line, &lineSize, stdin) == -1)
	{
		// reading line failed
		free(line);
		return '0';
	}
	ret = line[0];
	free(line);
	return (ret);
}

void setExpectations(MapData *mapData, unsigned int difficulty)
{
	mapData->coins.currently = 0;
	mapData->door.currently = 0;
	mapData->enemies.currently = 0;
	mapData->player.currently = 0;

	// General expectations
	mapData->door.expected = 1;
	mapData->player.expected = 1;

	if (difficulty == 0) // easy
	{
		mapData->coins.expected = 5;
		mapData->enemies.expected = 2;
	}
	else if (difficulty == 1) // normal
	{
		mapData->coins.expected = 10;
		mapData->enemies.expected = 5;
	}
	else // hard
	{
		mapData->coins.expected = 15;
		mapData->enemies.expected = 8;
	}
}