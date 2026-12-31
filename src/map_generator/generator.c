#include "aFrogsTale.h"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

static MapData mapData;

void drawGenerator(char *sizeInput, bool *editSizeInput)
{
	// char *text = "Follow the instructions in the shell\n";
	// int textLen = MeasureText(text, FONT_SIZE);
	// int screenWidth = GetScreenWidth();
	// int screenHeigth = GetScreenHeight();

	BeginDrawing();
	ClearBackground(BLACK);
	// DrawText(text, (screenWidth - textLen) / 2, screenHeigth / 2, FONT_SIZE, WHITE);
	if (GuiTextBox((Rectangle){100, 100, 100, 50}, sizeInput, sizeof(*sizeInput), *editSizeInput))
	{
		*editSizeInput = !(*editSizeInput);
		printf("%u ,%s\n", sizeof(*sizeInput), sizeInput);
	}
	EndDrawing();
}

bool loadGeneratorSprites()
{
	// currently do nothing!
	return true;
}

/* TODO:
	- optional parameters
*/

/*
Input values:
	- size x
	- size y
	- difficultty (checkbox)
	- for version 2: path & name
*/

bool generateMap()
{
	unsigned int difficulty = 0;
	mapData.x = 0;
	mapData.y = 0;

	while (!askForUnsignedInt("Input the map witdth: ", &mapData.x) || mapData.x < 5)
	{
		printf("Invalid input! Has to be a number greater than 4 \n");
	}
	while (!askForUnsignedInt("Input the map height: ", &mapData.y) || mapData.y < 5)
	{
		printf("Invalid input! Has to be a number greater than 4\n");
	}
	while (!askForUnsignedInt("How hard do you want it to be? (0/1/2 = Easy/Medium/Hard): ", &difficulty) || difficulty >= 3)
	{
		printf("Invalid input! Has to be a number between 0 and 2 (included)\n");
	}

	// add extra space for the outer walls
	mapData.x += 2;
	mapData.y += 2;

	mapData.map = initMap(mapData.x, mapData.y);
	if (mapData.map != NULL)
	{
		setExpectations(&mapData, difficulty);
		fillMap(&mapData);
		if (!saveMap(&mapData, "maps/generated/generated.map"))
			return false;
		return true;
	}
	else
	{
		return false;
	}
}

void runGenerator(AppData *data)
{
	// UI variables
	char widthInput[20] = "SizeX\0";
	char heightInput[20] = "SizeY\0";
	bool editSizeInput = false;

	// if (generateMap())
	// {
	// 	if (askForChar("Do you want to play the map (y/n): ") == 'y')
	// 	{
	// 		data->nextScreen = PlayGame;
	// 		data->mapPath = "maps/generated/generated.map";
	// 		changeScreen(data);
	// 		return;
	// 	}
	// }
	// else
	// {
	// 	printf("Map generation failed\n");
	// }

	while (!WindowShouldClose() && !IsKeyPressed(KEY_ESCAPE))
	{
		drawGenerator(widthInput, &editSizeInput);
	}
	data->nextScreen = MainMenu;
	changeScreen(data);
	// idea is to generate the gui boxes
}

void cleanGenerator()
{
	freeMap(mapData.map);
	mapData.map = NULL;
}