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
	while (!WindowShouldClose() && !IsKeyPressed(KEY_ESCAPE))
	{
		BeginDrawing();
		ClearBackground(BLACK);
		DrawText("Game currently not playable!", 0, 0, FONT_SIZE, WHITE);
		EndDrawing();
	}

	data->nextScreen = MainMenu;
	changeScreen(data);

	// This needs to be adapted to the screen handler ike argc is not beign passed here
	// if (argc == 2)
	// {
	// 	game.mapPath = argv[1];
	// 	printf("Loading the map from %s\n", game.mapPath);
	// }
	// else
	// {
	// 	game.mapPath = "maps/default.map";
	// 	printf("No game map provided, loading the default one (at maps/default.map)\n");
	// }

	// if (!initGame(&game))
	// 	return 0;

	// // Render the main menu screen
	// GameScreen gameScreen = PlayGame;
	// while (!IsKeyPressed(KEY_ENTER) && !WindowShouldClose())
	// {
	// 	if (IsKeyPressed(KEY_LEFT))
	// 	{
	// 		gameScreen = PlayGame;
	// 	}
	// 	else if (IsKeyPressed(KEY_RIGHT))
	// 	{
	// 		gameScreen = MapGenerator;
	// 	}
	// 	renderMenu(gameScreen);
	// }

	// // if MapGenerator
	// while (!WindowShouldClose() && gameScreen == MapGenerator)
	// {
	// 	renderMapGeneratorScreen();
	// }

	// // if Play game
	// while (!WindowShouldClose() && gameScreen == PlayGame)
	// {

	// 	while (game.state == Playing)
	// 	{
	// 		// Update entities & timers
	// 		updateTimers(&game.player, &game.enemiesData);
	// 		updatePlayer(&game.player, &game);
	// 		updateEnemies(&game);
	// 		updateCoins(&game.coinsData, &game);

	// 		// TODO move this check to its own door function?
	// 		if (game.coinsData.remaininCoins == 0)
	// 		{
	// 			game.door.isOpen = true;
	// 		}

	// 		// draw each frame
	// 		drawGame(&game);

	// 		// update the animation frames
	// 		updateAllAnimations(GetFrameTime(), &game);

	// 		// update the game state
	// 		updateGameState(&game);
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
	// 		// Display you died screen
	// 		renderEndScreen("You died", RED, game.score);
	// 	}
	// }
}