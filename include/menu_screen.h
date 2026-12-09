#ifndef MENU_SCREEN
#define MENU_SCREEN

#include <raylib.h>

typedef struct Level Level;

typedef struct LevelSquare {
    Level* level;
    Rectangle* rec;
} LevelSquare;

void DrawLevelButtonFrame(Rectangle* rec, bool hover);
void DrawLevelSquare(LevelSquare* levelSquare);
void DrawLevelSquareList(LevelSquare** levelSquares, int countLevels, Rectangle rec, int columns);
LevelSquare* createLevelSquare(Level* level, Rectangle* rec);
LevelSquare** createLevelSquareList(Level* levels[100], int countLevels, Vector2 initialPos);
void verifyMouseMenu(LevelSquare** levelSquares, int countLevels);
void DrawMenuScreen(LevelSquare** levelSquareList, int countLevels);
void DrawLevelNumber(char nChar[3], int posX, int posY, float fontSize, bool hover);

void LoadUITexturePack();
void UnloadUITextures(void);

#endif