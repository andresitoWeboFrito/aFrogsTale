#include "aFrogsTale.h"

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

// TODO: reset the animation to null once it has finished?
void renderPlayer(Player *player, Sprites *sprites)
{
	if (player->animation && player->animation->playing)
	{
		renderAnimation(player->animation, player->pos);
	}
	else if (player->lookDir == Right)
		DrawTexture(sprites->playerRight, player->pos.x * SPRITE_SIZE, player->pos.y * SPRITE_SIZE, WHITE);
	else
		DrawTexture(sprites->playerLeft, player->pos.x * SPRITE_SIZE, player->pos.y * SPRITE_SIZE, WHITE);
}

void renderCoins(CoinsData *coinsData, const Texture2D *coinSprite)
{
	for (size_t i = 0; i < coinsData->nCoins; i++)
	{
		Coin *coin = &coinsData->coins[i];
		if (!coin->collected)
		{
			DrawTexture(*coinSprite, coin->pos.x * SPRITE_SIZE, coin->pos.y * SPRITE_SIZE, WHITE);
		}
		else if (coin->animation && coin->animation->playing)
		{
			renderAnimation(coin->animation, coin->pos);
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

		if (enemy->state != EnemyDead)
		{
			if (enemy->animation && enemy->animation->playing)
				renderAnimation(enemy->animation, enemy->pos);
			else if (enemy->dir == Left)
				DrawTexture(sprites->enemyLeft, enemy->pos.x * SPRITE_SIZE, enemy->pos.y * SPRITE_SIZE, WHITE);
			else
				DrawTexture(sprites->enemyRight, enemy->pos.x * SPRITE_SIZE, enemy->pos.y * SPRITE_SIZE, WHITE);
		}
		else
			DrawTexture(sprites->enemyDead, enemy->pos.x * SPRITE_SIZE, enemy->pos.y * SPRITE_SIZE, WHITE);
	}
}

void renderCounters(const GameData *game)
{
	DrawText(TextFormat("Score: %04d", game->score), ((game->mapWidth / 2 - 0.5) * SPRITE_SIZE), (game->mapHeigth + 0.25) * SPRITE_SIZE, 20, WHITE);
	DrawText(TextFormat("Lives %d", game->player.lives), (game->mapWidth / 2 * SPRITE_SIZE), (game->mapHeigth + 0.75) * SPRITE_SIZE, 20, WHITE);
}
