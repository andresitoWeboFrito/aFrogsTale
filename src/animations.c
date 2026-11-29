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
				if (liveAnimations[i].actualFrame < (liveAnimations[i].data->nFrames)) // TODO: -1?
				{
					liveAnimations[i].actualFrame++; // As of now this counter goes from 0 to nFrames. and it should from 0 to nFrames - 1. Or?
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
// TODO : delet
// void updatePlayerAnimation(Player *player)
// {
// 	if (player->animation.live)
// 	{
// 		if (player->animation.actualFrame < player->animation.data->nFrames) // should be nFrames -1 ?
// 			player->animation.actualFrame++;
// 		else
// 		{
// 			player->animation.actualFrame = 0;
// 			player->animation.live = false;
// 		}
// 	}
// }

// // TODO: delete
// void updateOtherAnimations(CoinsData *coinsData)
// {
// 	for (size_t i = 0; i < coinsData->nCoins; i++)
// 	{
// 		AnimationInstance *animation = &coinsData->coins[i].currentAnimation;

// 		if (animation->live)
// 		{
// 			if (animation->actualFrame < animation->data->nFrames)
// 			{
// 				animation->actualFrame++;
// 			}
// 			else
// 			{
// 				animation->actualFrame = 0;
// 				animation->live = false;
// 			}
// 		}
// 	}
// }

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