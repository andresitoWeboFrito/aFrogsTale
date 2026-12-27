#include "aFrogsTale.h"

void freeMap(char **map)
{
	size_t i = 0;
	while (map[i])
	{
		free(map[i]);
		i++;
	}
	free(map);
	map = NULL;
}