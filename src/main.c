#include "aFrogsTale.h"

/*
TODOS:
	- create a relevant utils for each "function" (i.e. animation utils, enemies utils, map utils and so)
	- improve combat (more life points for enemies, different attacks, enemies attack back...)
	- add the bump with an enemy animation (hard coded?)
	- improve walls and borders
	- add different ground textures
	- add sounds
	- add main title and ui?
	- function to update all of the timers
	- move the update of the game state to somewhere else?
	- add a pointer to each entity (player, enemy, coins, etc) with the possible animations (database like)
	- make prettier Screens, selections and UI
	- Separate the handling of the window from the game data / etc
*/

int main(int argc, char **argv)
{
	AppData data;

	// init the thingis from main
	InitWindow(1280, 720, "aFrogsTale");
	SetExitKey(KEY_E);
	SetTargetFPS(60);
	// TODO: there should not be any exit key? and handle the exit from the screen / state
	data.currentScreen = MainMenu;
	data.nextScreen = NoScreen;

	// Run the screen(mainmenu, game, mapGenerator, map executor?)
	while (!WindowShouldClose())
	{
		// called once with the screen to run??
		runScreen(&data);
		// Draw from inside or outside?
		

		// handle the screen change??
		if (data.nextScreen != NoScreen)
		{
			// unload the old screen?
			// change to the new screen
			// init the new screen?
		}

	}

	GameData game;

	CloseWindow();
	return 0;
}
