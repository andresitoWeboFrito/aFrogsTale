#include "aFrogsTale.h"

void updatePlayer(Player *player, GameData *game, float *timer)
{
	// todo: update something more that the state?

	switch (player->state)
	{
	case PlayerIdle:
		if (player->lives <= 0)
		{
			changePlayerState(player, PlayerDead);
		}
		else
		{ // check for the keys and player movement
			checkPressedKeys(game, timer);
		}
		break;
	case PlayerAttacking:
		if (player->lives <= 0)
		{
			changePlayerState(player, PlayerDead);
		}
		else if (!player->animation.playing)
		{
			changePlayerState(player, PlayerIdle);
		}
		break;
	case PlayerDead:
		// stay on dead
		break;
	default:
		break;
	}
	
}


void changePlayerState(Player *player, PlayerState newState)
{
	player->state = newState;
	player->animation.timer = 0;
	player->animation.currentFrame = 0;
	if (newState == PlayerAttacking)
	{
		player->animation.playing = true;
	}
	else // dead or idle
	{
		player->animation.playing = true;
	}
}