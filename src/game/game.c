#include "game.h"
#include "aFrogsTale.h"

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

void runGame(AppData *data)
{
	GameData game;
	if (!initGame(&game, data->mapPath))
		return;

	while (!WindowShouldClose() && !IsKeyPressed(KEY_ESCAPE))
	{
		if (game.state == Playing)
		{
			// Update entities & timers
			updateTimers(&game.player, &game.enemiesData);
			updatePlayer(&game.player, &game);
			updateEnemies(&game);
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
		else if (game.state == Won)
		{
			// Display you Won screen
			renderEndScreen("You Won!", GREEN, game.score); // rename to draw?
		}
		else // died
		{
			// Display you died screen
			renderEndScreen("You died", RED, game.score); // rename to draw?
		}
	}

	data->nextScreen = MainMenu;
	changeScreen(data);

	// // if Play game
	// while (!WindowShouldClose() && gameScreen == PlayGame)
	// {

	// 	while (game.state == Playing)
	// 	{

	// 	}

	// 	// Display continue displaying the game for half a second
	// 	while (game.finishTimer < FINISH_TIME && game.state == Died)
	// 	{
	// 		drawGame(&game);
	// 		loopAnimationsAfterEnd(GetFrameTime(), &game);
	// 		game.finishTimer += GetFrameTime();
	// 	}

	// 	if (game.state == Won)
	// 	{
	// 		// Display you Won screen
	// 		renderEndScreen("You Won!", GREEN, game.score);
	// 	}
	// 	else
	// 	{
	//
	// }
}