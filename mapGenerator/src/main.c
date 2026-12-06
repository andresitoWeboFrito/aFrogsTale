#include "mapGenerator.h"

/* TODO:
	- optional parameters
	- check that there are no negative numbers inptued in the size before using atoi
*/

int main(int argc, char **argv)
{
	// expected parameters size in x, size in y, (opt name, difficulty)
	if (argc < 3)
	{
		printf("%sInsuficcient number of parameters given. Expected size(X) size(Y)!%s\n", TERM_RED, TERM_RESET);
	}
	else
	{
		MapData mapData;
		// TODO: add +2 to x and y to already leave space for the outer walls?
		mapData.x = atoi(argv[1]);
		mapData.y = atoi(argv[2]);

		mapData.map = initMap(mapData.x, mapData.y);
		if (mapData.map != NULL)
		{
			// TODO: move init of expectations to another func (could also be adjusted to difficulty?)
			mapData.coins.currently = 0;
			mapData.coins.expected = 3;
			mapData.door.currently = 0;
			mapData.door.expected = 1;
			mapData.enemies.currently = 0;
			mapData.enemies.expected = 3;
			mapData.player.currently = 0;
			mapData.player.expected = 1;
			
			addWalls(&mapData);
			saveMap(&mapData, "generated.map");
		}
	}
	return 0;
}