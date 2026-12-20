#include "aFrogsTale.h"

void updateCoins(CoinsData *coinsData, GameData *game)
{
	for (size_t i = 0; i < coinsData->nCoins; i++)
	{
		Coin *coin = &coinsData->coins[i];

		switch (coin->state)
		{
		case CoinIdle:
			// Check if the player is touching the coin
			if (isPosEqual(game->player.pos, coin->pos))
			{
				coinsData->remaininCoins--;
				game->score += 10;
				changeCoinState(coin, CoinCollected);
			}
			break;
		case CoinCollected:
			// once collected do nothing
			break;
		default:
			break;
		}

		setCoinAnimation(coin, &game->animationsDataBase);
	}
}

void changeCoinState(Coin *coin, CoinState newState)
{
	coin->state = newState;
	coin->animation.timer = 0;
	coin->animation.currentFrame = 0;
	if (newState == CoinCollected)
	{
		coin->animation.playing = true;
	}
	else // CoinIdle, but there are no transitions to it
	{
		coin->animation.playing = false;
	}
}

void setCoinAnimation(Coin *coin, const AnimationsDatabase *db)
{
	if (coin->state == CoinCollected)
	{
		coin->animation.data = &db->CollectCoin;
	}
	else // coin idle
	{
		coin->animation.data = NULL;
	}
}
