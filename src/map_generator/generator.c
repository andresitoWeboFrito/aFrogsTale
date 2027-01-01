#include "aFrogsTale.h"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

static MapData mapData;

void drawGenerator(InputData *input)
{
	// char *text = "Follow the instructions in the shell\n";
	// int textLen = MeasureText(text, FONT_SIZE);
	// int screenWidth = GetScreenWidth();
	// int screenHeigth = GetScreenHeight();

	BeginDrawing();
	ClearBackground(BLACK);
	// DrawText(text, (screenWidth - textLen) / 2, screenHeigth / 2, FONT_SIZE, WHITE);
	if (GuiTextBox((Rectangle){100, 100, 450, 70}, input->heigth, sizeof(input->heigth), input->activeBox == Height))
	{
		// TODO: move this to a toogle func?
		if (input->activeBox == Height)
		{
			input->activeBox = BoxNone;
			printf("Height box deactivated\n");
		}
		else
		{
			input->activeBox = Height;
			printf("Height box activated\n");
		}

		printf("%lu ,%s\n", sizeof(input->heigth), input->heigth);
	}

	if (GuiTextBox((Rectangle){100, 200, 450, 70}, input->width, sizeof(input->width), input->activeBox == Width))
	{
		// TODO: move this to a toogle func?
		if (input->activeBox == Width)
		{
			input->activeBox = BoxNone;
			printf("Width box deactivated\n");
		}
		else
		{
			input->activeBox = Width;
			printf("Width box activated\n");
		}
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
	InputData input;

	// Todo: move to init?
	input.activeBox = BoxNone;
	strncpy(input.heigth, "Input heigth", sizeof(input.heigth));
	strncpy(input.width, "Input width", sizeof(input.width));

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
		drawGenerator(&input);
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