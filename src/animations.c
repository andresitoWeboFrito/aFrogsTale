#include "aFrogsTale.h"

void updateAnimations(unsigned int *frameCounter, AnimationInstance *liveAnimations, GameData *game)
{
	if (*frameCounter >= (GAME_SPEED / ANIMATION_SPEED))
	{
		for (size_t i = 0; i < MAX_ANIMATIONS; i++)
		{
			AnimationInstance *anim = &liveAnimations[i];
			if (anim->live)
			{
				// I'm checking for every place in the array because a shorter animation can end early
				// and mark the end of the array if  I'm just checking up untill some place has the live flag to false.
				if (anim->actualFrame < (anim->data->nFrames - 1))
				{
					anim->actualFrame++;
					if (anim->actualFrame == anim->data->strikeFrame && anim->callback)
					{
						anim->callback(anim->owner, game);
					}
				}
				else if (anim->data->cyclic)
				{
					// if the animation is cyclic I want to start from the begining
					anim->actualFrame = 0;
				}
				else
				{
					anim->live = false;
					// TODO: now I can reset the owner directly here !
				}
			}
		}
		*frameCounter = 0;
	}
}

const AnimationInstance *addAnimation(AnimationInstance *liveAnimations, const AnimationData *newAnimationData, const void *owner, onStrikeCallback callback)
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
		animPtr->callback = callback;
		animPtr->owner = owner;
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