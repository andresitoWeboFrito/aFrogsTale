#include "aFrogsTale.h"

void updateAnimations(unsigned int *frameCounter, AnimationInstance *liveAnimations)
{
	if (*frameCounter >= (GAME_SPEED / ANIMATION_SPEED))
	{
		for (size_t i = 0; i < MAX_ANIMATIONS; i++)
		{
			if (liveAnimations[i].live)
			{
				// I'm checking for every place in the array because a shorter animation can end early
				// and mark the end of the array if  I'm just checking up untill some place has the live flag to false.
				if (liveAnimations[i].actualFrame < (liveAnimations[i].data->nFrames - 1))
				{
					liveAnimations[i].actualFrame++;
				}
				else
				{
					liveAnimations[i].live = false;
				}
			}
		}
		*frameCounter = 0;
	}
}

const AnimationInstance *addAnimation(AnimationInstance *liveAnimations, const AnimationData *newAnimationData)
{
	size_t i = 0;
	AnimationInstance *animPtr = NULL;

	while (i < MAX_ANIMATIONS && liveAnimations[i].live != false)
	{
		++i;
	}
	if (i == MAX_ANIMATIONS)
	{
		printf("%sCan't store more animations in the array\n%s", TERM_YELLOW, TERM_RESET);
		return animPtr;
	}

	if (newAnimationData != NULL)
	{
		animPtr = &liveAnimations[i];
		animPtr->actualFrame = 0;
		animPtr->live = true;
		animPtr->data = newAnimationData;
	}
	return animPtr;
}

void resetFinishedAnimations(Player *player, CoinsData *coinsData, EnemiesData *enemiesData)
{
	if (player->animation && !player->animation->live)
	{
		player->animation = NULL;
	}

	for (size_t i = 0; i < coinsData->nCoins; i++)
	{
		Coin *coin = &coinsData->coins[i];
		if (coin->animation && !coin->animation->live)
		{
			coin->animation = NULL;
		}
	}

	for (size_t i = 0; i < enemiesData->nEnemies; i++)
	{
		Enemy *enemy = &enemiesData->enemies[i];
		if (enemy->animation && !enemy->animation->live)
		{
			enemy->animation = NULL;
		}
	}
}