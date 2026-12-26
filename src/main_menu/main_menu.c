#include "aFrogsTale.h"

static MainMenuData menuData;

void renderMainMenu(Texture2D *mainMenu, MenuOptions option)
{
	DrawTexture(*mainMenu, 0, 0, WHITE);
	// TODO: maybe create a sprite for a map with each of the select options higlighted?
	int padding = 20;
	// handle the box
	if (option == OptionGame)
	{
		// paint box over the first option
		Rectangle selectedRec = {104 - (padding / 2), 552 - (padding / 2), 264 + padding, 88 + padding};
		DrawRectangleLinesEx(selectedRec, 3, GREEN);
	}
	else if (option == OptionMapGenerator)
	{
		// paint box over the map genrator option
		Rectangle selectedRec = {520 - (padding / 2), 552 - (padding / 2), 663 + padding, 88 + padding};
		DrawRectangleLinesEx(selectedRec, 3, GREEN);
	}
	// for OptionNone do neither of those
}

bool loadMainMenuSprites()
{
	return loadSprite(&menuData.menuSprite, "main_menu.png");
}

void runMainMenu(AppData *data)
{
	MenuOptions option = OptionNone;

	// TODO: check this exit condition
	while (!WindowShouldClose() && (!IsKeyPressed(KEY_ENTER) || option == OptionNone))
	{
		// Allow to select options
		if (IsKeyPressed(KEY_LEFT))
		{
			option = OptionGame;
		}
		else if (IsKeyPressed(KEY_RIGHT))
		{
			option = OptionMapGenerator;
		}

		BeginDrawing();
		ClearBackground(BLACK);
		renderMainMenu(&menuData.menuSprite, option);
		EndDrawing();
	}

	if (option == OptionGame)
	{
		data->nextScreen = PlayGame;
	}
	else // option == OptionMapGenerator
	{
		data->nextScreen = MapGenerator;
	}

	changeScreen(data);
}