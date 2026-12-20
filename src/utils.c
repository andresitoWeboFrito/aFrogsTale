#include "aFrogsTale.h"

bool isPosEqual(Position pos1, Position pos2)
{
	return (pos1.x == pos2.x && pos1.y == pos2.y);
}

Position calcNewPosition(Position oldPos, Direction direction)
{
	Position newPos;
	if (direction == Left)
	{
		newPos.x = oldPos.x - 1;
		newPos.y = oldPos.y;
	}
	else if (direction == Right)
	{
		newPos.x = oldPos.x + 1;
		newPos.y = oldPos.y;
	}
	else if (direction == Up)
	{
		newPos.x = oldPos.x;
		newPos.y = oldPos.y - 1;
	}
	else // direction == Down
	{
		newPos.x = oldPos.x;
		newPos.y = oldPos.y + 1;
	}
	return newPos;
}

// TODO: change to use the required data instead of the whole game
TileStatus checkTile(Position desiredTile, GameData *game)
{
	for (size_t i = 0; i < game->enemiesData.nEnemies; i++)
	{
		Enemy *enemy = &game->enemiesData.enemies[i];
		if (enemy->state != EnemyDead && isPosEqual(enemy->pos, desiredTile))
		{
			// there is an enemy on the desired tile
			return (TileStatus){.free = false, .item = EnemyEntity, .itemPtr = enemy};
		}
	}
	if (game->player.state != PlayerDead && isPosEqual(desiredTile, game->player.pos))
	{
		// the player is on the tile
		return (TileStatus){.free = false, .item = PlayerEntity, .itemPtr = &game->player};
	}
	else if (game->map[desiredTile.y][desiredTile.x] == '#')
	{
		// there is a wall on the tile
		return (TileStatus){.free = false, .item = WallEntity, .itemPtr = NULL};
	}
	else
	{
		for (size_t i = 0; i < game->coinsData.nCoins; i++)
		{
			Coin *coin = &game->coinsData.coins[i];
			if (coin->state != CoinCollected && isPosEqual(desiredTile, coin->pos))
			{
				return (TileStatus){.free = true, .item = CoinEntity, .itemPtr = coin};
			}
		}

		// if nothing, then we have an empty tile
		return (TileStatus){.free = true, .item = None, .itemPtr = NULL};
	}
}

// TODO: this only needs the info of the timers, not the whole game
void updateTimers(Player *player, EnemiesData *enemiesData)
{
	float deltaTime = GetFrameTime();

	// TODO: update the player timer once it is in the player struct

	for (size_t i = 0; i < enemiesData->nEnemies; i++)
	{
		Enemy *enemy = &enemiesData->enemies[i];

		if (enemy->state != EnemyDead)
		{
			enemy->movementTimer = enemy->movementTimer + deltaTime;
		}
	}
}

void calcMovementDirections(Position endPos, Position initialPos, Direction *longDir, Direction *shortDir)
{
	// Calc the whole distance
	int xDistance = endPos.x - initialPos.x;
	int yDistance = endPos.y - initialPos.y;

	if (abs(xDistance) > abs(yDistance)) // the long is x axis, the short is y axis
	{
		// calc long direction
		if (xDistance > 0)
			*longDir = Right;
		else
			*longDir = Left;

		// calc short direction
		if (yDistance > 0)
			*shortDir = Down;
		else
			*shortDir = Up;
	}
	else
	{
		// calc long direction
		if (yDistance > 0)
			*longDir = Down;
		else
			*longDir = Up;

		// calc short direction
		if (xDistance > 0)
			*shortDir = Right;
		else
			*shortDir = Left;
	}
}

double calcDistance(Position pos1, Position pos2)
{
	int xDistance = pos1.x - pos2.x;
	int yDistance = pos1.y - pos2.y;

	return sqrt(xDistance * xDistance + yDistance * yDistance);
}