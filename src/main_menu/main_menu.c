#include "aFrogsTale.h"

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
		Rectangle selectedRec = {520 - (padding/2), 552 - (padding/2), 663 + padding, 88 + padding};
		DrawRectangleLinesEx(selectedRec, 3, GREEN);
	}
	// for OptionNone do neither of those
}

void runMainMenu()
{
	// Create init main menu func?
	Texture2D mainMenu;
	loadSprite(&mainMenu, "main_menu.png");
	MenuOptions option = OptionNone;

	// TODO: check this exit condition
	while ((!IsKeyPressed(KEY_ESCAPE)) && (!IsKeyPressed(KEY_ENTER) || option == OptionNone))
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
		renderMainMenu(&mainMenu, option);
		// TODO: render function with a box in the selecte option
		EndDrawing();
	}

	if (IsKeyPressed(KEY_ESCAPE))
	{
		printf("exited because of esc\n");
	}
	else
	{
		printf("Exited because enter\n");
	}
}