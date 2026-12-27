#include "aFrogsTale.h"

void changeScreen(AppData *data)
{
	// I need to know the current screen to know what to clean?
	// it is not the same to clean the game than the main screen
	if (data->currentScreen == PlayGame)
	{
		// resize to the default size
		SetWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
	}

	// stop the current screen?
	// clean the actual screen
	cleanScreen(data->currentScreen);
	// if the transition is allowed?
	data->currentScreen = data->nextScreen;
	data->nextScreen = NoScreen;
}

void runScreen(AppData *data)
{
	// Func to run whatever screen is currently selected
	// Is this called multiple times
	// or just one and the loop is inside the func?

	if (data->currentScreen == MainMenu)
	{
		runMainMenu(data);
	}
	else if (data->currentScreen == MapGenerator)
	{
		runGenerator(data);
	}
	else if (data->currentScreen == PlayGame)
	{
		runGame(data);
	}
	// else if()...
}

void cleanScreen(Screens current)
{
	if (current == PlayGame)
	{
		cleanGame();
	}
	else if (current == MapGenerator)
	{
		cleanGenerator();
	}
	else
	{
		// no cleanup needed for the rest?
	}
}