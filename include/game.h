#ifndef GAME_H
#define GAME_H


/******************************************************************************
 * Includes
******************************************************************************/
#include "raylib.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>


/******************************************************************************
 * Defines
******************************************************************************/
// Global constants
#define SPRITE_SIZE 64
#define MAX_COINS 100 // TODO: all of these should use dinamyc memory instead?
#define MAX_ENEMIES 100
#define MOVEMENT_TIMER 0.2f
#define GAME_SPEED 60
#define ANIMATION_SPEED 12
#define ENEMY_MOVEMENT_TIMER 1.5f // this is one movement every 1,5 seconds
#define DEFAULT_FRAME_TIME 0.2f
#define FAST_FRAME_TIME 0.1f
#define FINISH_TIME 0.5f
#define FONT_SIZE 20
#define BIG_FONT_SIZE 40

// escape codes for printf
#define TERM_GREEN "\033[32m"
#define TERM_RED "\033[31m"
#define TERM_YELLOW "\033[33m"
#define TERM_RESET "\033[0m"

typedef void (*EventCallback)(const void *, void *);


/******************************************************************************
 * Enums
******************************************************************************/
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

typedef enum
{
	PlayerIdle,
	PlayerDead,
	PlayerAttacking
} PlayerState;

typedef enum
{
	CoinIdle,
	CoinCollected
} CoinState;

typedef enum
{
	MainMenu,
	PlayGame,
	MapGenerator
} GameScreen;


/******************************************************************************
 * Structs
******************************************************************************/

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
	float timer;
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
	Texture2D mainMenu;
} ScreenSprites;

typedef struct
{
	Position pos;
	AnimationInstance animation;
	CoinState state;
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
	AnimationInstance animation;
	EnemyState state;
	int lives;
	// TODO: add a pointer to the posible animations?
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
	int lives;
	AnimationInstance animation;
	PlayerState state;
	float movementTimer;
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
	float finishTimer;
} GameData;


/******************************************************************************
 * Functions
******************************************************************************/

/* Functons of animation_utils.c */
bool loadSprite(Texture2D *texture, const char *name);
bool loadAnimation(AnimationData *animationData, const char *name, float frameTime, int eventFrame, bool loop);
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
void renderPlayer(const Player *player, const Sprites *sprites);
void renderCoins(const CoinsData *coinsData, const Texture2D *coinSprite);
void renderExit(const DoorInfo *door, const Texture2D *openDoorSprite, const Texture2D *closeDoorSprite);
void renderEnemies(const EnemiesData *enemiesData, const Sprites *sprites);
void renderAnimation(const AnimationInstance *animation, Position pos);
void renderCounters(const GameData *game);
void renderEndScreen(char *msg, Color color, size_t score);
void renderMenu();
void renderMapGeneratorScreen();

/* Functions of input.c */
void checkPressedKeys(GameData *game);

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
bool isCollidingWithEnemies(Position playerPos, const EnemiesData *enemiesData);
void checkMovementCollisions(GameData *game, Direction playerDir);

/* Functions of animations.c */
void updateAllAnimations(float deltaTime, GameData *game);
void updateAnimation(AnimationInstance *anim, float deltaTime, void *owner, GameData *game);
void loopAnimationsAfterEnd(float deltaTime, GameData *game);
void loopAnimation(AnimationInstance *anim, float deltaTime);

/* Functions of enemies.c */
void updateEnemies(GameData *game);
void calcNewEnemyPos(Position playerPos, Enemy *enemy, GameData *game);
void changeEnemyState(Enemy *enemy, EnemyState newState);
void setEnemyAnimation(Enemy *enemy, const AnimationsDatabase *db);

/* Fucntions of init.c */
bool initGame(GameData *game);
void initAnimation(AnimationInstance *animation, AnimationData *animData, EventCallback callback);
void initPlayer(Player *player);
void addEnemy(EnemiesData *enemiesData, Position pos, AnimationsDatabase *animationDB);
void addCoin(CoinsData *coinsData, Position pos);

/* Functions of player.c */
void updatePlayer(Player *player, GameData *game);
void changePlayerState(Player *player, PlayerState newState);
void setPlayerAnimation(Player *player, const AnimationsDatabase *db);

/* Functions of coins.c */
void updateCoins(CoinsData *coinsData, GameData *game);
void changeCoinState(Coin *coin, CoinState newState);
void setCoinAnimation(Coin *coin, const AnimationsDatabase *db);

#endif // GAME_H