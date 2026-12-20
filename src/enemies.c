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

		switch (enemy->state)
		{
		case EnemyIdle:
			// handle the movement
			if (enemy->movementTimer > ENEMY_MOVEMENT_TIMER)
			{
				// Check if the player is in "viewing distance"
				TileStatus nextTile = checkTile(calcNewPosition(enemy->pos, enemy->dir), game);

				if (!nextTile.free && nextTile.item == PlayerEntity)
				{
					// attackPlayer(&game->player, enemy, game->liveAnimations, &game->animationsDataBase);
					printf("Enemy %lu, Idle->Attack\n", i);
					changeEnemyState(enemy, EnemyAttacking);
				}
				else if (calcDistance(game->player.pos, enemy->pos) <= enemy->viewDistance)
				{
					calcNewEnemyPos(game->player.pos, enemy, game);
				}
				// reset timer
				enemy->movementTimer = 0;
			}
			if (enemy->lives <= 0)
			{
				printf("Enemy %lu, Idle->Dead\n", i);
				changeEnemyState(enemy, EnemyDead);
			}
			break;
		case EnemyAttacking:
			// add the animation and attack event here?
			// and stay untill the animation is completed?
			if (enemy->lives <= 0)
			{
				printf("Enemy %lu, Attacking->Dead\n", i);
				changeEnemyState(enemy, EnemyDead);
			}
			else if (!enemy->animation.playing)
			{
				printf("Enemy %lu, Attacking->Idle\n", i);
				changeEnemyState(enemy, EnemyIdle);
			}

			break;
		case EnemyDead:
			// once dead stay dead. Play the dead sprite (or animation in case I do it in the future)
			break;
		default:
			break;
		}
		// update the animation data to be the one of the correct animation
		setEnemyAnimation(enemy, &game->animationsDataBase);
	}
}

void changeEnemyState(Enemy *enemy, EnemyState newState)
{
	enemy->state = newState;
	// restart the animation?
	enemy->animation.timer = 0;
	enemy->animation.currentFrame = 0;
	if (newState == EnemyIdle || newState == EnemyAttacking)
	{
		enemy->animation.playing = true;
	}
	else // dead
	{
		enemy->animation.playing = false;
	}
}

void setEnemyAnimation(Enemy *enemy, const AnimationsDatabase *db)
{
	// TODO: maybe move this outisde, before the updateAllAnimations call?

	if (enemy->state == EnemyIdle && enemy->dir == Left)
	{
		enemy->animation.data = &db->EnemyIdleLeft;
	}
	else if (enemy->state == EnemyIdle && enemy->dir == Right)
	{
		enemy->animation.data = &db->EnemyIdleRight;
	}
	else if (enemy->state == EnemyAttacking && enemy->dir == Left)
	{
		enemy->animation.data = &db->EnemyBasicAttackLeft;
	}
	else if (enemy->state == EnemyAttacking && enemy->dir == Right)
	{
		enemy->animation.data = &db->EnemyBasicAttackRight;
	}
	else
	{
		enemy->animation.data = NULL;
	}
}
