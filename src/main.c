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
	- add a map selector
	- add a map editor
	- unload everything after a scene has ended OR only load the sprites once (main title and so)

BUGS:
 - If the map is not correctly loaded it just stays in a loop printing that it faied. Should it ust go to the main menu?
	*/

bool loadSprites()
{

	if (!loadMainMenuSprites())
		return false;
	else if (!loadGameSprites())
		return false;
	else if (!loadGeneratorSprites())
		return false;
	else
		return true;
}

int main(int argc, char **argv)
{
	AppData data;

	// init the thingis from main
	InitWindow(1280, 720, "aFrogsTale");
	SetExitKey(KEY_E);
	SetTargetFPS(GAME_SPEED);
	// TODO: there should not be any exit key? and handle the exit from the screen / state
	data.currentScreen = MainMenu;
	data.nextScreen = NoScreen;

	if (argc == 2)
	{
		data.mapPath = argv[1];
		printf("Loading the map from %s\n", data.mapPath);
	}
	else
	{
		data.mapPath = "maps/default.map";
		printf("No game map provided, loading the default one (at maps/default.map)\n");
	}
	// Do I need an init function?
	if (!loadSprites())
	{
		printf("%sCouldn't load the game sprites!\n%s", TERM_RED, TERM_RESET);
	}

	// Run the screen(mainmenu, game, mapGenerator, map executor?)
	while (!WindowShouldClose())
	{
		// called once with the screen to run??
		runScreen(&data);
	}
	CloseWindow();
	return 0;
}
