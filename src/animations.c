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
		updateAnimation(&coin->animation, deltaTime, NULL, game);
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
			if ((int)anim->currentFrame == anim->data->eventFrame && anim->callback)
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

void loopAnimation(AnimationInstance *anim, float deltaTime)
{
	anim->timer += deltaTime;

	if (anim->playing && (anim->timer >= anim->data->frameTime))
	{
		anim->timer = 0;

		if (anim->currentFrame < (anim->data->nFrames - 1))
		{
			anim->currentFrame++;
		}
		else // loop at the last frame
		{
			anim->currentFrame = 0;
		}
	}
}

void loopAnimationsAfterEnd(float deltaTime, GameData *game)
{
	// update the player animation
	loopAnimation(&game->player.animation, deltaTime);

	// loop enemy
	for (size_t i = 0; i < game->enemiesData.nEnemies; i++)
	{
		Enemy *enemy = &game->enemiesData.enemies[i];
		// if enemy != dead ?
		loopAnimation(&enemy->animation, deltaTime);
	}
	// loop coins
	for (size_t i = 0; i < game->coinsData.nCoins; i++)
	{
		Coin *coin = &game->coinsData.coins[i];
		loopAnimation(&coin->animation, deltaTime);
	}
}
