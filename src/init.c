#include "aFrogsTale.h"

void initLiveAnimations(AnimationInstance *liveAnimations)
{
	for (size_t i = 0; i < MAX_ANIMATIONS; i++)
	{
		liveAnimations[i].playing = false;
		liveAnimations[i].currentFrame = 0;
		liveAnimations[i].data = NULL;
	}
}

void addEnemy(EnemiesData *enemiesData, Position pos)
{
	if (enemiesData && enemiesData->nEnemies + 1 < MAX_ENEMIES)
	{
		// add a new enemy
		enemiesData->enemies[enemiesData->nEnemies].dir = Left;
		enemiesData->enemies[enemiesData->nEnemies].pos = pos;
		enemiesData->enemies[enemiesData->nEnemies].movementTimer = 0;
		enemiesData->enemies[enemiesData->nEnemies].viewDistance = 3;
		enemiesData->enemies[enemiesData->nEnemies].animation = NULL;
		enemiesData->enemies[enemiesData->nEnemies].state = EnemyIdle;

		enemiesData->nEnemies++;
	}
	else
	{
		// null ptr or maximum number of enemies reached
		if (enemiesData->nEnemies + 1 >= MAX_ENEMIES)
			printf("Maximum number of enemies reached!\n");
		// TODO: make program fail?
	}
}

void addCoin(CoinsData *coinsData, Position pos)
{
	if (coinsData && coinsData->nCoins + 1 < MAX_COINS)
	{
		// add a new coin
		coinsData->coins[coinsData->nCoins].pos = pos;
		coinsData->coins[coinsData->nCoins].collected = false;
		coinsData->coins[coinsData->nCoins].animation = NULL;
		coinsData->nCoins++;
	}
	else
	{
		// null ptr or maximum number of coins reached
		if (coinsData->nCoins + 1 >= MAX_COINS)
			printf("Maximum number of coins reached!\n");
		// TODO: make program fail?
	}
}