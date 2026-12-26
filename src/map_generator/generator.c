#include "aFrogsTale.h"

void renderGenerator()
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

void runGenerator(AppData *data)
{
	while (!WindowShouldClose() && !IsKeyPressed(KEY_ESCAPE))
	{
		renderGenerator(); // rename to draw bc includes beginDrawing and end Drawing?
	}
	data->nextScreen = MainMenu;
	changeScreen(data);
}
