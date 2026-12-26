#include "aFrogsTale.h"

void drawGenerator()
{
	char *text = "Map Generator is not yet available :(\0";
	int textLen = MeasureText(text, FONT_SIZE);
	int screenWidth = GetScreenWidth();
	int screenHeigth = GetScreenHeight();

	BeginDrawing();
	ClearBackground(BLACK);
	DrawText(text, (screenWidth - textLen) / 2, screenHeigth / 2, FONT_SIZE, WHITE);
	EndDrawing();
}

bool loadGeneratorSprites()
{
	// currently do nothing!
	return true;
}

/* TODO:
	- optional parameters
	- check that there are no negative numbers inptued in the size before using atoi
*/

bool generateMap()
{

	MapData mapData;
	// TODO: add +2 to x and y to already leave space for the outer walls?

	while (!askForUnsignedInt("Input the map witdth: ", &mapData.x))
	{
		printf("Invalid input! Has to be a number greater than 0\n");
	}
	while (!askForUnsignedInt("Input themap height: ", &mapData.y))
	{
		printf("Invalid input! Has to be a number greater than 0\n");
	}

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
		return true;
	}
	else
	{
		return false;
	}
}

void runGenerator(AppData *data)
{
	drawGenerator();
	generateMap();

	while (!WindowShouldClose() && !IsKeyPressed(KEY_ESCAPE))
	{
		drawGenerator();
	}
	data->nextScreen = MainMenu;
	changeScreen(data);
}
