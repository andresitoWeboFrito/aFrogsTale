#include "aFrogsTale.h"

void runMainMenu()
{
	// Create init main menu func?
	Texture2D mainMenu;
	loadSprite(&mainMenu, "main_menu.png");

	while (!IsKeyPressed(KEY_ENTER)) // & selected screen != MainMenu / none
	{
		// Allow to select options

		BeginDrawing();
		ClearBackground(BLACK);
		DrawTexture(mainMenu, 0, 0, WHITE);
		EndDrawing();
	}
}