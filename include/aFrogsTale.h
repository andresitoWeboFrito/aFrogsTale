#ifndef A_FROGS_TALE_H
#define A_FROGS_TALE_H

// This going to be programmed using the raylib because apparently is of the easiest thing to do
#include "raylib.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>

// global consts
#define SPRITE_SIZE 64
#define MAX_COINS 100 // TODO: all of these should use dinamyc memory instead?
#define MAX_ENEMIES 100
#define MAX_ANIMATIONS 100
#define MOVEMENT_TIMER 0.2f
#define GAME_SPEED 60
#define ANIMATION_SPEED 12
#define ENEMY_MOVEMENT_TIMER 1.5f // this is one movement every 1,5 seconds
#define DEFAULT_FRAME_TIME 0.2f

// escape codes for printf
#define TERM_GREEN "\033[32m"
#define TERM_RED "\033[31m"
#define TERM_YELLOW "\033[33m"
#define TERM_RESET "\033[0m"

typedef void (*EventCallback)(const void *, void *);

// enums
typedef enum
{
	Left,
	Right,
	Up,
	Down
} Direction;

typedef enum
{
	Playing,
	Won,
	Died
} GameState;

typedef enum
{
	EnemyEntity,
	PlayerEntity,
	WallEntity,
	CoinEntity,
	DoorEntity,
	None
} Item;

typedef enum
{
	EnemyIdle,
	EnemyDead,
	EnemyAttacking
} EnemyState;

// structs
typedef struct
{
	size_t x;
	size_t y;
} Position;

typedef struct
{
	Texture2D spriteSheet;
	unsigned int nFrames;
	float frameTime;
	int eventFrame;
	bool loop; // Since I'm going to couple the animations to the state. I dont know if I need a loop flag, or just to loop the state
} AnimationData;

typedef struct
{
	const AnimationData *data;
	unsigned int currentFrame;
	float animationTimer;
	EventCallback callback;
	bool playing;
} AnimationInstance;

typedef struct
{
	AnimationData PlayerBasicAttackLeft;
	AnimationData PlayerBasicAttackRight;
	AnimationData CollectCoin;
	AnimationData EnemyBasicAttackLeft;
	AnimationData EnemyBasicAttackRight;
	AnimationData EnemyIdleLeft;
	AnimationData EnemyIdleRight;
} AnimationsDatabase;

typedef struct
{
	Texture2D playerRight;
	Texture2D playerLeft;
	Texture2D wall;
	Texture2D ground;
	Texture2D coin;
	Texture2D doorClosed;
	Texture2D doorOpen;
	Texture2D enemyLeft;
	Texture2D enemyRight;
	Texture2D enemyDead;
} Sprites;

typedef struct
{
	Position pos;
	const AnimationInstance *animation;
	bool collected;
} Coin;

typedef struct
{
	Coin coins[MAX_COINS];
	size_t nCoins;
	size_t remaininCoins;
} CoinsData;

typedef struct
{
	Position pos;
	Direction dir;
	float movementTimer;
	unsigned int viewDistance;
	const AnimationInstance *animation;
	EnemyState state;
	unsigned int lives;
} Enemy;

typedef struct
{
	Enemy enemies[MAX_ENEMIES];
	size_t nEnemies;
} EnemiesData;

typedef struct
{
	Position pos;
	Direction lookDir;
	unsigned int lives;
	const AnimationInstance *animation;
} Player;

typedef struct
{
	Position pos;
	bool isOpen;
} DoorInfo;

typedef struct
{
	Item item;
	void *itemPtr;
	bool free;
} TileStatus;

typedef struct
{
	char **map;
	char *mapPath;
	size_t mapWidth;
	size_t mapHeigth;
	Player player;
	GameState state;
	Sprites sprites;
	AnimationsDatabase animationsDataBase;
	CoinsData coinsData;
	EnemiesData enemiesData;
	size_t score;
	DoorInfo door;
	AnimationInstance liveAnimations[MAX_ANIMATIONS];
} GameData;

/* Functons of animation_utils.c */
bool loadSprite(Texture2D *texture, const char *name);
bool loadAnimation(AnimationData *animationData, const char *name, float frameTime,  int eventFrame, bool loop);
bool loadAllSpritesAndAnimations(Sprites *sprites, AnimationsDatabase *animations);

/* Functions of map.c */

char **reallocMap(char **oldMap);
size_t countLines(char **map);
char **loadMap(const char *path);
char *formatLine(const char *buffer);
void parseMap(GameData *game);
bool checkMap(char **map);
bool checkWalls(char **map);
bool checkItems(char **map);

/* Functions of render.c */
void renderBackground(char **map, const Sprites *sprites);
void renderPlayer(Player *player, Sprites *sprites);
void renderCoins(CoinsData *coinsData, const Texture2D *coinSprite);
void renderExit(const DoorInfo *door, const Texture2D *openDoorSprite, const Texture2D *closeDoorSprite);
void renderEnemies(const EnemiesData *enemiesData, const Sprites *sprites);
void renderAnimation(const AnimationInstance *animation, Position pos);
void renderCounters(const GameData *game);

/* Functions of input.c */
void checkPressedKeys(GameData *game, float *timer);

/* Functions of utils.c */
bool isPosEqual(Position pos1, Position pos2);
Position calcNewPosition(Position oldPos, Direction direction);
TileStatus checkTile(Position desiredTile, GameData *game);
void updateTimers(Player *player, EnemiesData *enemiesData);
void calcMovementDirections(Position endPos, Position initialPos, Direction *longDir, Direction *shortDir);
double calcDistance(Position pos1, Position pos2);

/* Functions of combat.c */
void playerAttack(Player *player, AnimationInstance *liveAnimations, const AnimationsDatabase *animationDB);
Enemy *findAttackedEnemy(Position playerPos, Direction attackDir, EnemiesData *enemiesData);
void onPlayerStrikeFrame(const void *owner, void *gameData);
void onEnemyStrikeFrame(const void *owner, void *gameData);

/* Functions of collisions.c */
void checkCollisionWithCoins(CoinsData *coinsData, Position player, size_t *score, AnimationInstance *liveAnimations, const AnimationsDatabase *animationsDatabase);
bool isCollidingWithEnemies(Position playerPos, const EnemiesData *enemiesData);
void checkMovementCollisions(GameData *game, Direction playerDir);

/* Functions of animations.c */
// void bumpIntoEnemy(const Player *player, Position enemyPosition, const Sprites *sprites);
void updatePlayerAnimation(Player *player);
void updateOtherAnimations(CoinsData *coinsData);
const AnimationInstance *addAnimation(AnimationInstance *liveAnimations, const AnimationData *newAnimationData, const void *owner, EventCallback callback);
void updateAnimations(unsigned int *frameCounter, AnimationInstance *liveAnimations, GameData *game);
void resetFinishedAnimations(Player *player, CoinsData *coinsData, EnemiesData *enemiesData);

/* Functions of enemies.c */
void updateEnemies(GameData *game);
void calcNewEnemyPos(Position playerPos, Enemy *enemy, GameData *game);

/* Fucntions of init.c */
void addCoin(CoinsData *coinsData, Position pos);
void addEnemy(EnemiesData *enemiesData, Position pos);
void initLiveAnimations(AnimationInstance *liveAnimations);

#endif // A_FROGS_TALE_H