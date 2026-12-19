#include "aFrogsTale.h"

void checkPressedKeys(GameData *game, float *timer)
{
	// Movement keys (with a timer!)
	if (*timer >= MOVEMENT_TIMER)
	{
		if (IsKeyDown(KEY_D))
		{
			checkMovementCollisions(game, Right);
			game->player.lookDir = Right;
			*timer = 0;
		}
		else if (IsKeyDown(KEY_A))
		{
			checkMovementCollisions(game, Left);
			game->player.lookDir = Left;
			*timer = 0;
		}
		else if (IsKeyDown(KEY_S))
		{
			checkMovementCollisions(game, Down);
			*timer = 0;
		}
		else if (IsKeyDown(KEY_W))
		{
			checkMovementCollisions(game, Up);
			*timer = 0;
		}
	}

	if (IsKeyPressed(KEY_SPACE))
	{
		//onPlayerStrikeFrame(&game->player, game);
		changePlayerState(&game->player, PlayerAttacking);

		// playerAttack(&game->player, game->liveAnimations, &game->animationsDataBase);
	}
}