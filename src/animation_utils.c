#include "aFrogsTale.h"

bool loadSprite(Texture2D *texture, const char *name)
{
	// Build the full path to the file
	char fullPath[256];
	fullPath[0] = '\0';
	strcat(fullPath, "sprites/");
	strncat(fullPath, name, sizeof(fullPath) - (sizeof(name) + 1));

	*texture = LoadTexture(fullPath);
	if (!IsTextureValid(*texture))
	{
		printf("%sUnable to load the %s sprite!\n%s", TERM_RED, name, TERM_RESET);
		return false;
	}
	return true;
}

bool loadAnimation(AnimationData *animationData, const char *name, float frameTime, int eventFrame, bool loop)
{
	// Build the full path to the file
	char fullPath[256];
	fullPath[0] = '\0';
	strcat(fullPath, "sprites/");
	strncat(fullPath, name, sizeof(fullPath) - (sizeof(name) + 1));

	animationData->spriteSheet = LoadTexture(fullPath);
	if (!IsTextureValid(animationData->spriteSheet))
	{
		printf("%sUnable to load the %s sprite sheet!\n%s", TERM_RED, name, TERM_RESET);
		return false;
	}

	animationData->nFrames = animationData->spriteSheet.width / SPRITE_SIZE;
	animationData->frameTime = frameTime;

	if (eventFrame >= (int)animationData->nFrames)
	{
		printf("%sThe event frame for %s is out of bounds. Max is %i (= nFrames - 1), inputed is %i\n %s", TERM_YELLOW, name, (animationData->nFrames - 1), eventFrame, TERM_RESET);
		animationData->eventFrame = -1;
	}
	else
		animationData->eventFrame = eventFrame;
	animationData->loop = loop;

	return true;
}

bool loadAllSpritesAndAnimations(Sprites *sprites, AnimationsDatabase *animations)
{
	// Sprites
	if (!loadSprite(&sprites->coin, "coin.png"))
		return false;
	else if (!loadSprite(&sprites->doorClosed, "door_closed.png"))
		return false;
	else if (!loadSprite(&sprites->doorOpen, "door_open.png"))
		return false;
	else if (!loadSprite(&sprites->enemyLeft, "enemy_left.png"))
		return false;
	else if (!loadSprite(&sprites->enemyRight, "enemy_right.png"))
		return false;
	else if (!loadSprite(&sprites->enemyDead, "enemy_dead.png"))
		return false;
	else if (!loadSprite(&sprites->ground, "ground.png"))
		return false;
	else if (!loadSprite(&sprites->playerLeft, "player_left.png"))
		return false;
	else if (!loadSprite(&sprites->playerRight, "player_right.png"))
		return false;
	else if (!loadSprite(&sprites->wall, "wall.png"))
		return false;

	// Animations
	else if (!loadAnimation(&animations->PlayerBasicAttackRight, "player_attack_right.png", DEFAULT_FRAME_TIME, 3, false))
		return false;
	else if (!loadAnimation(&animations->PlayerBasicAttackLeft, "player_attack_left.png", DEFAULT_FRAME_TIME, 3, false))
		return false;
	else if (!loadAnimation(&animations->CollectCoin, "collect_coin.png", DEFAULT_FRAME_TIME, -1, false))
		return false;
	else if (!loadAnimation(&animations->EnemyBasicAttackLeft, "enemy_attack_left.png", DEFAULT_FRAME_TIME, 3, false))
		return false;
	else if (!loadAnimation(&animations->EnemyBasicAttackRight, "enemy_attack_right.png", DEFAULT_FRAME_TIME, 3, false))
		return false;
	else if (!loadAnimation(&animations->EnemyIdleLeft, "enemy_idle_left.png", DEFAULT_FRAME_TIME, -1, true))
		return false;
	else if (!loadAnimation(&animations->EnemyIdleRight, "enemy_idle_right.png", DEFAULT_FRAME_TIME, -1, true))
		return false;
	else
		return true;
}