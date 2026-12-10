#include "aFrogsTale.h"

// TODO:  change this so the check tile only takes what it needs
void calcNewEnemyPos(Position playerPos, Enemy *enemy, GameData *game)
{
	Direction longDir;
	Direction shortDir;
	calcMovementDirections(playerPos, enemy->pos, &longDir, &shortDir);
	// store the new direction (only left or right because is where it looks to)
	if (longDir == Left || longDir == Right)
		enemy->dir = longDir;
	else
		enemy->dir = shortDir;

	Position newPos = calcNewPosition(enemy->pos, longDir);
	// Check the tile
	TileStatus tileStatus = checkTile(newPos, game);
	if (tileStatus.free)
	{
		enemy->pos = newPos;
	}
	else if (tileStatus.item != PlayerEntity) // if just before the player don"t change to the other dir
	{
		// The desired tile is blocked, try with the shortest direction
		newPos = calcNewPosition(enemy->pos, shortDir);
		tileStatus = checkTile(newPos, game);
		if (tileStatus.free)
		{
			enemy->pos = newPos;
		}
		else
		{
			// The second option of tile is also blocked. Can't move the enemy
			return;
		}
	}
}

void updateEnemies(GameData *game)
{
	for (size_t i = 0; i < game->enemiesData.nEnemies; i++)
	{
		Enemy *enemy = &game->enemiesData.enemies[i];

		// handle the idle animation
		// TODO: i dont knwo if this should be moved to another place
		if (enemy->alive && enemy->animation == NULL)
		{
			enemy->animation = addAnimation(game->liveAnimations, &game->animationsDataBase.EnemyIdleLeft, enemy, NULL);
		}

		// handle the movement
		if (enemy->alive && enemy->movementTimer > ENEMY_MOVEMENT_TIMER)
		{
			// Check if the player is in "viewing distance"
			TileStatus nextTile = checkTile(calcNewPosition(enemy->pos, enemy->dir), game);

			if (!nextTile.free && nextTile.item == PlayerEntity)
			{
				attackPlayer(&game->player, enemy, game->liveAnimations, &game->animationsDataBase);
			}
			else if (calcDistance(game->player.pos, enemy->pos) <= enemy->viewDistance)
			{
				calcNewEnemyPos(game->player.pos, enemy, game);
			}
			enemy->movementTimer = 0;
		}
	}
}

void attackPlayer(Player *player, Enemy *enemy, AnimationInstance *liveAnimations, const AnimationsDatabase *db)
{
	// if (enemy->animation == NULL) // TODO: maybe I need a state machine for this to only update when the state is different to attacking
	// {
		if (enemy->dir == Left)
		{
			printf("Attacking enemy to the left\n");
			enemy->animation = addAnimation(liveAnimations, &db->EnemyBasicAttackLeft, enemy, onEnemyStrikeFrame);
		}
		else
		{
			printf("Attacking enemy to the right\n");
			enemy->animation = addAnimation(liveAnimations, &db->EnemyBasicAttackRight, enemy, onEnemyStrikeFrame);
		}
	// }
}
