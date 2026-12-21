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
*/

void updateGameState(GameData *game)
{
	if (game->player.state == PlayerDead)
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

void drawGame(const GameData *game)
{
	BeginDrawing();
	ClearBackground(BLACK);
	renderBackground(game->map, &game->sprites);
	renderExit(&game->door, &game->sprites.doorOpen, &game->sprites.doorClosed);
	renderEnemies(&game->enemiesData, &game->sprites);
	renderPlayer(&game->player, &game->sprites);
	renderCoins(&game->coinsData, &game->sprites.coin);
	renderCounters(game);
	EndDrawing();
}

void runGame(GameData *game)
{
}

int main(int argc, char **argv)
{
	GameData game;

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
	while (!WindowShouldClose())
	{
		while (game.state == Playing)
		{
			updateTimers(&game.player, &game.enemiesData);

			// update the player
			updatePlayer(&game.player, &game);

			// Update the enemies
			updateEnemies(&game);

			// Update the coins
			updateCoins(&game.coinsData, &game);

			// TODO move this check to its own door function?
			if (game.coinsData.remaininCoins == 0)
			{
				game.door.isOpen = true;
			}

			// draw each frame
			drawGame(&game);

			// update the animation frames
			updateAllAnimations(GetFrameTime(), &game);

			// update the game state
			updateGameState(&game);
		}

		// Display continue displaying the game for half a second
		while (game.finishTimer < FINISH_TIME && game.state == Died)
		{
			drawGame(&game);
			loopAnimationsAfterEnd(GetFrameTime(), &game);
			game.finishTimer += GetFrameTime();
		}

		if (game.state == Won)
		{
			// display you won screen
			BeginDrawing();
			ClearBackground(BLACK);
			DrawText("You Won!", 0, 0, 12, GREEN);
			EndDrawing();
		}
		else
		{
			// display died screen
			BeginDrawing();
			ClearBackground(BLACK);
			DrawText("You Died :(!", 0, 0, 12, RED);
			EndDrawing();
		}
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
