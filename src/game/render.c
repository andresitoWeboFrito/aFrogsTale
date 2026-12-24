#include "game.h"

void renderBackground(char **map, const Sprites *sprites)
{
	// so this has to be a funtion that renders the map (i.e the background?)
	// so at the moment only walls and ground?
	// player can be painted on top I suppose

	for (size_t y = 0; y < countLines(map); y++)
	{
		for (size_t x = 0; x < strlen(map[y]); x++)
		{
			if (map[y][x] == '#')
				DrawTexture(sprites->wall, x * SPRITE_SIZE, y * SPRITE_SIZE, WHITE);
			else
				DrawTexture(sprites->ground, x * SPRITE_SIZE, y * SPRITE_SIZE, WHITE);
		}
	}
}

void renderAnimation(const AnimationInstance *animation, Position pos)
{
	// TODO: maybe put the rectangle with the Animation struct to not create it eeevery time
	// Create the rectangle to take out only one sprite from the sprite sheet
	Rectangle frameRectangle = {0.0f, 0.0f, (float)animation->data->spriteSheet.width / animation->data->nFrames, SPRITE_SIZE};

	// Move the rectangle to the current frame from the animation
	frameRectangle.x = SPRITE_SIZE * animation->currentFrame;

	Vector2 posVector = {.x = pos.x * SPRITE_SIZE, .y = pos.y * SPRITE_SIZE};
	DrawTextureRec(animation->data->spriteSheet, frameRectangle, posVector, WHITE);
}

void renderPlayer(const Player *player, const Sprites *sprites)
{
	if (player->state == PlayerIdle)
	{
		// TODO: this needs to be changed after having idle animations for the player
		if (player->lookDir == Right)
			DrawTexture(sprites->playerRight, player->pos.x * SPRITE_SIZE, player->pos.y * SPRITE_SIZE, WHITE);
		else
			DrawTexture(sprites->playerLeft, player->pos.x * SPRITE_SIZE, player->pos.y * SPRITE_SIZE, WHITE);
	}
	else if (player->state == PlayerAttacking && player->animation.playing)
	{
		renderAnimation(&player->animation, player->pos);
	}
}

void renderCoins(const CoinsData *coinsData, const Texture2D *coinSprite)
{
	for (size_t i = 0; i < coinsData->nCoins; i++)
	{
		const Coin *coin = &coinsData->coins[i];
		if (coin->state == CoinIdle)
		{
			DrawTexture(*coinSprite, coin->pos.x * SPRITE_SIZE, coin->pos.y * SPRITE_SIZE, WHITE);
		}
		else if (coin->state == CoinCollected && coin->animation.playing) // the coin state check is redundant
		{
			renderAnimation(&coin->animation, coin->pos);
		}
	}
}

void renderExit(const DoorInfo *door, const Texture2D *openDoorSprite, const Texture2D *closeDoorSprite)
{
	if (door->isOpen)
		DrawTexture(*openDoorSprite, door->pos.x * SPRITE_SIZE, door->pos.y * SPRITE_SIZE, WHITE);
	else
		DrawTexture(*closeDoorSprite, door->pos.x * SPRITE_SIZE, door->pos.y * SPRITE_SIZE, WHITE);
}

void renderEnemies(const EnemiesData *enemiesData, const Sprites *sprites)
{
	for (size_t i = 0; i < enemiesData->nEnemies; i++)
	{
		const Enemy *enemy = &enemiesData->enemies[i];

		if (enemy->state == EnemyDead)
		{
			DrawTexture(sprites->enemyDead, enemy->pos.x * SPRITE_SIZE, enemy->pos.y * SPRITE_SIZE, WHITE);
		}
		else if (enemy->animation.playing)
		{
			renderAnimation(&enemy->animation, enemy->pos);
		}
		else
		{
			printf("%sTrying to display animation for enemy, but animation.playing is false!\n%s", TERM_RED, TERM_RESET);
			if (enemy->state == EnemyIdle)
				printf("EnemyState is idle\n");
			else
				printf("EnemyState is Attacking\n");
		}
	}
}

void renderCounters(const GameData *game)
{
	char *score = TextFormat("Score %04lu", game->score);
	char *lives = TextFormat("Lives %d", game->player.lives);
	int screenWidth = GetScreenWidth();
	int scoreWidth = MeasureText(score, FONT_SIZE);
	int livesWidth = MeasureText(lives, FONT_SIZE);

	DrawText(score, (screenWidth - scoreWidth) / 2, (game->mapHeigth + 0.25) * SPRITE_SIZE, FONT_SIZE, WHITE);
	DrawText(lives, (screenWidth - livesWidth) / 2, (game->mapHeigth + 0.75) * SPRITE_SIZE, FONT_SIZE, WHITE);
}

void renderEndScreen(char *msg, Color color, size_t score)
{
	char *scoreText = TextFormat("Score %04lu", score);
	int scoreLen = MeasureText(scoreText, FONT_SIZE);
	int msgLen = MeasureText(msg, FONT_SIZE);
	int screenWidth = GetScreenWidth();
	int screenHeigth = GetScreenHeight();

	BeginDrawing();
	ClearBackground(BLACK);
	DrawText(msg, (screenWidth - msgLen) / 2, screenHeigth / 2, FONT_SIZE, color);
	DrawText(scoreText, (screenWidth - scoreLen) / 2, screenHeigth * 3 / 4, FONT_SIZE, WHITE);
	EndDrawing();
}

// void renderMenu(Screens selectedScreen)
// {
// 	char *title = "A Frogs Tale\0";
// 	char *play = "Play  Game\0";
// 	char *mapGen = "Map Generator\0";

// 	int titleLen = MeasureText(title, BIG_FONT_SIZE);
// 	int playLen = MeasureText(play, FONT_SIZE);
// 	int mapGenLen = MeasureText(mapGen, FONT_SIZE);
// 	int screenWidth = GetScreenWidth();
// 	int screenHeigth = GetScreenHeight();

// 	BeginDrawing();
// 	ClearBackground(BLACK);
// 	DrawText(title, (screenWidth - titleLen) / 2, screenHeigth / 3, BIG_FONT_SIZE, WHITE);
// 	DrawText(play, (screenWidth - playLen) / 4, screenHeigth * 3 / 4, FONT_SIZE, WHITE);
// 	DrawText(mapGen, (screenWidth - mapGenLen) * 3 / 4, screenHeigth * 3 / 4, FONT_SIZE, WHITE);

// 	if (selectedScreen == PlayGame)
// 	{
// 		Rectangle selectedBox = {(screenWidth - playLen) / 4 - 10, screenHeigth * 3 / 4 - 10, playLen + 20, FONT_SIZE + 20};
// 		DrawRectangleLinesEx(selectedBox, 3, GREEN);
// 	}
// 	else if (selectedScreen == MapGenerator)
// 	{
// 		Rectangle selectedBox = {(screenWidth - mapGenLen) * 3 / 4 - 10, screenHeigth * 3 / 4 - 10, mapGenLen + 20, FONT_SIZE + 20};
// 		DrawRectangleLinesEx(selectedBox, 3, GREEN);
// 	}

// 	EndDrawing();
// }

// void renderMapGeneratorScreen()
// {
// 	char *text = "Map Generator is not yet available :(\0";
// 	int textLen = MeasureText(text, FONT_SIZE);
// 	int screenWidth = GetScreenWidth();
// 	int screenHeigth = GetScreenHeight();

// 	BeginDrawing();
// 	ClearBackground(BLACK);
// 	DrawText(text, (screenWidth - textLen) / 2, screenHeigth / 2, FONT_SIZE, WHITE);
// 	EndDrawing();
// }