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

		// state check, DELETE THIS
		if (enemy->state == EnemyIdle)
			printf("enemy n: %lu, State: IDLE \n", i);
		else if (enemy->state == EnemyAttacking)
			printf("enemy n: %lu, State: ATTACK \n", i);
		else
			printf("enemy n: %lu, State: DEAD \n", i);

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
					//  change state to attack
					enemy->state = EnemyAttacking; // todo> I need a better switch of state?
												   //  TODO: where do I change the animation?
				}
				else if (calcDistance(game->player.pos, enemy->pos) <= enemy->viewDistance)
				// TODO: should this be splitted in the change of state and actions in betwen each state
				{
					calcNewEnemyPos(game->player.pos, enemy, game);
				}
				// reset timer
				enemy->movementTimer = 0;
			}
			if (enemy->lives == 0) // TODO: change to int so it doesn"t underflows?
			{
				enemy->state = EnemyDead;
			}
			break;
		case EnemyAttacking:
			// add the animation and attack event here?
			// and stay untill the animation is completed?
			if (enemy->lives == 0) // TODO: change to int so it doesn"t underflows
			{
				enemy->state = EnemyDead;
			}

			break;
		case EnemyDead:
			// once dead stay dead. Play the dead sprite (or animation in case I do it in the future)
			break;
		default:
			break;
		}
	}
}

void changeState(Enemy *enemy, EnemyState newState)
{
	enemy->state = newState;
	// restart the animation?
	enemy->animation.timer = 0;
	enemy->animation.currentFrame = 0;
	// TODO: do I also change here the animData?
}
