#include "aFrogsTale.h"

bool initGame(GameData *game)
{
	game->map = loadMap(game->mapPath);
	if (!game->map)
	{
		return false;
	}

	game->coinsData.nCoins = 0;
	game->enemiesData.nEnemies = 0;
	game->door.isOpen = false;
	game->state = Playing;
	game->score = 0;
	initPlayer(&game->player);

	if (!checkMap(game->map))
		return false;

	parseMap(game);

	InitWindow(game->mapWidth * SPRITE_SIZE, (game->mapHeigth + 1.5) * SPRITE_SIZE, "aFrogsTale");
	if (!loadAllSpritesAndAnimations(&game->sprites, &game->animationsDataBase))
		return false;

	SetTargetFPS(GAME_SPEED);

	return true;
}

void initAnimation(AnimationInstance *animation, AnimationData *animData, EventCallback callback)
{
	animation->data = animData;
	animation->currentFrame = 0;
	animation->timer = 0;
	animation->callback = callback;
	if (animData)
		animation->playing = true;
	else
		animation->playing = false;
}

void initPlayer(Player *player)
{
	player->lookDir = Right;
	player->lives = 3;
	initAnimation(&player->animation, NULL, NULL); // TODO: change to use the callback once it is working
	player->state = PlayerIdle;
}

void addEnemy(EnemiesData *enemiesData, Position pos, AnimationsDatabase *animationDB)
{
	if (enemiesData && enemiesData->nEnemies + 1 < MAX_ENEMIES)
	{
		Enemy *enemy = &enemiesData->enemies[enemiesData->nEnemies];

		// add a new enemy
		enemy->pos = pos;
		enemy->dir = Left;
		enemy->movementTimer = 0;
		enemy->viewDistance = 3;
		initAnimation(&enemy->animation, &animationDB->EnemyIdleLeft, NULL); // TODO: change to use the calback once I have the animations working
		enemy->state = EnemyIdle;
		enemy->lives = 1;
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
		Coin *coin = &coinsData->coins[coinsData->nCoins];

		// add a new coin
		coin->pos = pos;
		coin->collected = false;
		coin->state = CoinIdle;
		initAnimation(&coin->animation, NULL, NULL);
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