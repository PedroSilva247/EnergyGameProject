#include "../../include/config.h"
#include "../../include/screen.h"
#include <raylib.h>


bool quit = false;

int windowWidth = 1200;
int windowHeight = 960;

int countLevels = 0;
Level** levels;


int startMapX = 100;
int startMapY = 100;
float tile = 50.0f;
int trapDamage = 3;
int recoverEnergy = 5;
int recoverHealsMoreThanMax = 1;
Screen currentScreen = SCREEN_START;
GameplayScreenToDraw* gameplayScreenToDraw;
Font fontDefault;
