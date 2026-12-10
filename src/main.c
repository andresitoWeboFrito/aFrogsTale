#include "aFrogsTale.h"

/*
TODOS:
	- sync enemy with attack animation
	- add more animations (collecting coins, door opening, etc)
	- create a relevant utils for each "function" (i.e. animation utils, enemies utils, map utils and so)
	- improve combat (more life points for enemies, different attacks, enemies attack back...)
	- add map generator
	- add the bump with an enemy animation (hard coded?)
	- improve walls and borders
	- add different ground textures
	- add sounds
	- add main title and ui?
	- function to update all of the timers
	- move the update of the game state to somewhere else?

BUGS to fix:
- When the player is going to be strike to death, the game just ends without knowign why
- I can not really dodge because the animations happens so fast
	*/

bool initGame(GameData *game)
{
	game->map = loadMap(game->mapPath);
	if (!game->map)
	{
		return false;
	}

	game->player.lookDir = Right;
	game->player.lives = 3;
	game->player.animation = NULL;
	game->coinsData.nCoins = 0;
	game->enemiesData.nEnemies = 0;
	game->door.isOpen = false;
	game->state = Playing;
	game->score = 0;
	initLiveAnimations(game->liveAnimations);

	if (!checkMap(game->map))
		return false;

	parseMap(game);

	InitWindow(game->mapWidth * SPRITE_SIZE, (game->mapHeigth + 1.5) * SPRITE_SIZE, "aFrogsTale");
	if (!loadAllSpritesAndAnimations(&game->sprites, &game->animationsDataBase))
		return false;

	SetTargetFPS(GAME_SPEED);

	return true;
}

void updateGameState(GameData *game)
{
	if (game->player.lives <= 0)
	{
		game->state = Died;
	}
	else if (game->coinsData.remaininCoins == 0 && isPosEqual(game->player.pos, game->door.pos))
	{
		game->state = Won;
	}
	else
	{
		game->state = Playing;
	}
}

int main(int argc, char **argv)
{
	GameData game;
	float timer = 0;
	unsigned int frameCounter = 0;

	if (argc == 2)
	{
		game.mapPath = argv[1];
		printf("Loading the map from %s\n", game.mapPath);
	}
	else
	{
		game.mapPath = "maps/default.map";
		printf("No game map provided, loading the default one (at maps/default.map)\n");
	}

	if (!initGame(&game))
		return 0;
	while (!WindowShouldClose() && game.state == Playing)
	{
		// TODO: move the timer to the player struct
		timer = timer + GetFrameTime();
		updateTimers(&game.player, &game.enemiesData);

		// Check the player inputs
		checkPressedKeys(&game, &timer);

		// Actions of the enemies
		updateEnemies(&game);

		// draw each frame
		BeginDrawing();
		ClearBackground(BLACK);
		renderBackground(game.map, &game.sprites);
		renderExit(&game.door, &game.sprites.doorOpen, &game.sprites.doorClosed);
		renderCoins(&game.coinsData, &game.sprites.coin);
		renderEnemies(&game.enemiesData, &game.sprites);
		renderPlayer(&game.player, &game.sprites);
		renderCounters(&game);
		EndDrawing();

		// update the animation frames
		updateAnimations(&frameCounter, game.liveAnimations, &game);
		resetFinishedAnimations(&game.player, &game.coinsData, &game.enemiesData);
		// update the frame counter
		++frameCounter;
		// update the game state
		updateGameState(&game);
	}
	CloseWindow();

	if (game.state == Won)
		printf("%sYou Won!\n%s", TERM_GREEN, TERM_RESET);
	else
		// TODO: this has to be color coded, to be well displayed against the raylib logger. But which color?
		printf("%sYou didn't won, but hey you can always try again ;)\n", TERM_YELLOW);

	printf("%sYour score was: %lu\n", TERM_GREEN, game.score);
	return 0;
}
