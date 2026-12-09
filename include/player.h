#ifndef PLAYER
#define PLAYER

#include "map.h"
#include "config.h"
#include <raylib.h>


#define MAX_EFFECTS 5

extern Texture2D playerDownTex;
extern Texture2D playerUpTex;
extern Texture2D playerLeftTex;
extern Texture2D playerRightTex;
extern Texture2D playerArmorDownTex;
extern Texture2D playerArmorUpTex;
extern Texture2D playerArmorLeftTex;
extern Texture2D playerArmorRightTex;

typedef struct Level Level;

typedef struct {
    int keyUp, keyDown, keyLeft, keyRight;
} ControlKeys;


typedef enum {DIR_UP, DIR_DOWN, DIR_RIGHT, DIR_LEFT};
typedef struct Player {
	int x;
	int y;
    int energy;
    int crystals;                //Cristais do Player
    float radius;
    ControlKeys* controlKeys;
    Vector2* positionPixel;
    //Texture2D sprites[4];
    char direction;
    //int direction; 
    char badEffects[MAX_EFFECTS][20]; 
    int nBadEffects;
    char goodEffects[MAX_EFFECTS][20];
    int nGoodEffects;
} Player;



void LoadPlayerTextures(void);

void UnloadPlayerTextures(void);

void DrawPlayer(Player* player);

Player* createPlayer(int x, int y, int energy, float radius, ControlKeys* controlKeys);

ControlKeys* createControlKeys(int keyUp, int keyLeft, int keyDown, int keyRight);

void updatePlayer(Player* player);

void movePlayer(char axis, int step, Level* level, Player* player);

char verifyPlayerTile(Player* player, Map* map);

void getCrystal(Player* player, Map* map);

void hitTrap(Player* player, Level* level);

void clearGoodEffects(Player* player);

void getRecover(Player* player, Level* level);

int generateRandomNumber(int min, int max);

void getRandomEvent(Player* player, Map* map);

bool playerWinLevel(Player* player, Level* level);

#endif