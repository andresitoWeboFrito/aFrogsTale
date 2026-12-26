#include "game.h"

void updatePlayer(Player *player, GameData *game)
{
	// todo: update something more that the state?

	switch (player->state)
	{
	case PlayerIdle:
		if (player->lives <= 0)
		{
			printf("Player, Idle->Dead\n");
			changePlayerState(player, PlayerDead);
		}
		else
		{
			// check for the keys and player movement
			checkInput(game);
		}
		break;
	case PlayerAttacking:
		if (player->lives <= 0)
		{
			printf("Player, Attack->Dead\n");
			changePlayerState(player, PlayerDead);
		}
		else if (!player->animation.playing)
		{
			printf("Player, Attack->Idle\n");
			changePlayerState(player, PlayerIdle);
		}
		break;
	case PlayerDead:
		// stay on dead
		break;
	default:
		break;
	}

	setPlayerAnimation(player, &game->animationsDataBase);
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
		player->animation.playing = false;
	}
}

void setPlayerAnimation(Player *player, const AnimationsDatabase *db)
{
	if (player->state == PlayerAttacking && player->lookDir == Left)
	{
		player->animation.data = &db->PlayerBasicAttackLeft;
	}
	else if (player->state == PlayerAttacking && player->lookDir == Right)
	{
		player->animation.data = &db->PlayerBasicAttackRight;
	}
	else
	{
		player->animation.data = NULL;
	}
}

void checkInput(GameData *game)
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
		printf("Player, Idle->Attack\n");
		changePlayerState(&game->player, PlayerAttacking);
	}
}
