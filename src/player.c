#include "aFrogsTale.h"

void updatePlayer(Player *player)
{
	// todo: update something more that the state?

	switch (player->state)
	{
	case PlayerIdle:
		if (player->lives <= 0)
		{
			player->state = PlayerDead;
		}
		//  if pressed attack key -> player attack
		break;
	case PlayerAttacking:
		if (player->lives <= 0)
		{
			player->state = PlayerDead;
		}
		//  if anim finished -> idle
		break;
	case PlayerDead:
		// stay on dead
		//  play ythe dead anim if we hav
		break;
	default:
		break;
	}
}