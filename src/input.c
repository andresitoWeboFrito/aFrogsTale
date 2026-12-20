#include "aFrogsTale.h"

void checkPressedKeys(GameData *game)
{
	// Movement keys (with a timer!)
	if (game->player.movementTimer >= MOVEMENT_TIMER)
	{
		if (IsKeyDown(KEY_D))
		{
			checkMovementCollisions(game, Right);
			game->player.lookDir = Right;
			game->player.movementTimer = 0;
		}
		else if (IsKeyDown(KEY_A))
		{
			checkMovementCollisions(game, Left);
			game->player.lookDir = Left;
			game->player.movementTimer = 0;
		}
		else if (IsKeyDown(KEY_S))
		{
			checkMovementCollisions(game, Down);
			game->player.movementTimer = 0;
		}
		else if (IsKeyDown(KEY_W))
		{
			checkMovementCollisions(game, Up);
			game->player.movementTimer = 0;
		}
	}

	if (IsKeyPressed(KEY_SPACE))
	{
		//onPlayerStrikeFrame(&game->player, game);
		changePlayerState(&game->player, PlayerAttacking);

		// playerAttack(&game->player, game->liveAnimations, &game->animationsDataBase);
	}
}