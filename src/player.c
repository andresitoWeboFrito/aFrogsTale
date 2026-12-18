#include "aFrogsTale.h"

void updatePlayer(GameData *game)
{
	// todo: update something more that the state?

	switch (game->player.state)
	{
	case PlayerIdle:
		/* code */
		//if lives <0 -> dead
		// if pressed attack key -> player attack
		break;
	case PlayerAttacking:
	//if lives < 0 -> dead
	// if anim finished -> idle
		break;
	case PlayerDead:
	//stay on dead 
	// play ythe dead anim if we hav
		break;
	default:
		break;
	}
}