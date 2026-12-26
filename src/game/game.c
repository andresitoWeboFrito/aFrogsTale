#include "game.h"
#include "aFrogsTale.h"

static GameData gameData;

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

void loadGameSprites()
{
	loadAllSpritesAndAnimations(&gameData.sprites, &gameData.animationsDataBase);
	// if (!loadAllSpritesAndAnimations(&game->sprites, &game->animationsDataBase))
	//	return false;
}

void runGame(AppData *data)
{
	if (!initGame(&gameData, data->mapPath))
		return;

	while (!WindowShouldClose() && !IsKeyPressed(KEY_ESCAPE))
	{
		if (gameData.state == Playing)
		{
			// Update entities & timers
			updateTimers(&gameData.player, &gameData.enemiesData);
			updatePlayer(&gameData.player, &gameData);
			updateEnemies(&gameData);
			updateCoins(&gameData.coinsData, &gameData);

			// TODO move this check to its own door function?
			if (gameData.coinsData.remaininCoins == 0)
			{
				gameData.door.isOpen = true;
			}
			// draw each frame
			drawGame(&gameData);

			// update the animation frames
			updateAllAnimations(GetFrameTime(), &gameData);

			// update the gameData state
			updateGameState(&gameData);
		}
		else if (gameData.state == Won)
		{
			// Display you Won screen
			renderEndScreen("You Won!", GREEN, gameData.score); // rename to draw?
		}
		else // died
		{
			// Display you died screen
			renderEndScreen("You died", RED, gameData.score); // rename to draw?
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