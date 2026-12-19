#include "aFrogsTale.h"

void updateAllAnimations(float deltaTime, GameData *game)
{
	// update the player animation
	updateAnimation(&game->player.animation, deltaTime, &game->player, game);

	// loop enemy
	for (size_t i = 0; i < game->enemiesData.nEnemies; i++)
	{
		Enemy *enemy = &game->enemiesData.enemies[i];
		// if enemy != dead ?
		updateAnimation(&enemy->animation, deltaTime, enemy, game);
	}
	// loop coins
	for (size_t i = 0; i < game->coinsData.nCoins; i++)
	{
		Coin *coin = &game->coinsData.coins[i];
		if (!coin->collected) // todo: the animationhas to play the first time...
		{
			updateAnimation(&coin->animation, deltaTime, NULL, game);
		}
	}
}

void updateAnimation(AnimationInstance *anim, float deltaTime, void *owner, GameData *game)
{
	anim->timer += deltaTime; // TODO> maybe after the animation update?

	if (anim->playing && (anim->timer >= anim->data->frameTime))
	{
		anim->timer = 0;

		if (anim->currentFrame < (anim->data->nFrames - 1))
		{
			anim->currentFrame++;
			if (anim->currentFrame == anim->data->eventFrame && anim->callback)
			{
				anim->callback(owner, game);
			}
		}
		else if (anim->data->loop)
		{
			anim->currentFrame = 0;
		}
		else
		{
			anim->playing = false;
		}
	}
}

// DEPRECATED
// void updateAnimations(unsigned int *frameCounter, AnimationInstance *liveAnimations, GameData *game)
// {
// 	if (*frameCounter >= (GAME_SPEED / ANIMATION_SPEED))
// 	{
// 		for (size_t i = 0; i < MAX_ANIMATIONS; i++)
// 		{
// 			AnimationInstance *anim = &liveAnimations[i];
// 			if (anim->playing)
// 			{
// 				// I'm checking for every place in the array because a shorter animation can end early
// 				// and mark the end of the array if  I'm just checking up untill some place has the live flag to false.
// 				if (anim->currentFrame < (anim->data->nFrames - 1))
// 				{
// 					anim->currentFrame++;
// 					if (anim->currentFrame == anim->data->eventFrame && anim->callback)
// 					{
// 						//anim->callback(anim->owner, game);
// 					}
// 				}
// 				else if (anim->data->loop)
// 				{
// 					// if the animation is cyclic I want to start from the begining
// 					anim->currentFrame = 0;
// 				}
// 				else
// 				{
// 					anim->playing = false;
// 					// TODO: now I can reset the owner directly here !
// 				}
// 			}
// 		}
// 		*frameCounter = 0;
// 	}
// }
// DEPRECATED
// const AnimationInstance *addAnimation(AnimationInstance *liveAnimations, const AnimationData *newAnimationData, const void *owner, EventCallback callback)
// {
// 	size_t i = 0;
// 	AnimationInstance *animPtr = NULL;

// 	while (i < MAX_ANIMATIONS && liveAnimations[i].playing != false)
// 	{
// 		++i;
// 	}
// 	if (i == MAX_ANIMATIONS)
// 	{
// 		printf("%sCan't store more animations in the array\n%s", TERM_YELLOW, TERM_RESET);
// 		return animPtr;
// 	}

// 	if (newAnimationData != NULL)
// 	{
// 		animPtr = &liveAnimations[i];
// 		animPtr->currentFrame = 0;
// 		animPtr->playing = true;
// 		animPtr->data = newAnimationData;
// 		animPtr->callback = callback;
// 		//animPtr->owner = owner;
// 	}
// 	return animPtr;
// }

// deprecated

// void resetFinishedAnimations(Player *player, CoinsData *coinsData, EnemiesData *enemiesData)
// {
// 	if (player->animation && !player->animation->playing)
// 	{
// 		player->animation = NULL;
// 	}

// 	for (size_t i = 0; i < coinsData->nCoins; i++)
// 	{
// 		Coin *coin = &coinsData->coins[i];
// 		if (coin->animation && !coin->animation->playing)
// 		{
// 			coin->animation = NULL;
// 		}
// 	}

// 	for (size_t i = 0; i < enemiesData->nEnemies; i++)
// 	{
// 		Enemy *enemy = &enemiesData->enemies[i];
// 		if (enemy->animation && !enemy->animation->playing)
// 		{
// 			enemy->animation = NULL;
// 		}
// 	}
// }