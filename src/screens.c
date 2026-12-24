#include "aFrogsTale.h"

void changeScreen(Screens newScreen)
{
	// I need to know the current screen to know what to clean?
	// it is not the same to clean the game than the main screen

	// stop the current screen?
	// clean the actual screen
	// init the next screen? or is that 
	// running the next screen from here?
}

void runScreen(AppData *data)
{
	// Func to run whatever screen is currently selected
	// Is this called multiple times 
	// or just one and the loop is inside the func?

	if (data->currentScreen == MainMenu)
	{
		runMainMenu();
	}
	//else if()...
}

void cleanScreen(/*tbd*/)
{
	// I suposse I need a func to clean the allocated resources (sprites, map, etc)
	// Mainly for the game
}