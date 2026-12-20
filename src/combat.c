#include "aFrogsTale.h"

// TODO: right now the attack direction will only be left or right
void playerAttack(Player *player, AnimationInstance *liveAnimations, const AnimationsDatabase *animationDB)
{
	if (player->lookDir == Right)
	{
		// player->animation = addAnimation(liveAnimations, &animationDB->PlayerBasicAttackRight, player, onPlayerStrikeFrame);
	}
	else
	{
		// player->animation = addAnimation(liveAnimations, &animationDB->PlayerBasicAttackLeft, player, onPlayerStrikeFrame);
	}
}
Enemy *findAttackedEnemy(Position playerPos, Direction attackDir, EnemiesData *enemiesData)
{
	Enemy *attackedEnemy = NULL;
	// since the attack is to the next tile to it, the tile in wich the attack lands is calculated the same as when the player moves in one direction
	Position attackedTile = calcNewPosition(playerPos, attackDir);
	for (size_t i = 0; i < enemiesData->nEnemies; i++)
	{
		Enemy *enemy = &enemiesData->enemies[i];
		if (isPosEqual(enemy->pos, attackedTile) && enemy->state != EnemyDead)
		{
			attackedEnemy = enemy;
			return attackedEnemy;
		}
	}

	return attackedEnemy;
}

void onPlayerStrikeFrame(const void *owner, void *gameData)
{
	const Player *player = (Player *)owner;
	GameData *game = (GameData *)gameData;

	TileStatus attackedTile = checkTile(calcNewPosition(player->pos, player->lookDir), game);

	if (!attackedTile.free && attackedTile.item == EnemyEntity)
	{
		Enemy *attackedEnemy = (Enemy *)attackedTile.itemPtr;
		attackedEnemy->lives--; // TODO: this should be enemy lives - 1
		game->score = game->score + 100;
	}
}
void onEnemyStrikeFrame(const void *owner, void *gameData)
{
	const Enemy *enemy = (Enemy *)(owner);
	GameData *game = (GameData *)gameData;

	if (enemy->state != EnemyAttacking)
	{
		printf("%sDebug!%s Enemy attack callback is still ongoing after enemy is dead\n", TERM_RED, TERM_RESET);
		return;
	}

	TileStatus attackedTile = checkTile(calcNewPosition(enemy->pos, enemy->dir), game);

	if (!attackedTile.free && attackedTile.item == PlayerEntity)
	{
		Player *player = (Player *)attackedTile.itemPtr;
		player->lives = player->lives - 1;
	}
}
