#include <raylib.h>
#include <string.h>
#include "../../include/gameplay_screen.h"
#include "../../include/map.h"
#include "../../include/level.h"
#include "../../include/player.h"
#include "../../include/config.h"
#include "../../include/mapElements.h"
#include "../../include/ui.h"
#include "../../include/effects.h"
#include "../../include/screen.h"
#include "../../include/sound.h"
#define N 6

#define MAX_LEVEL_ENERGY 10
static int confirmingrestart = 0;



ScreenGameplay currentScreenGameplay = SCREEN_GAMEPLAY_GAMEPLAY;


void DrawHeader(Player* player, Level* level, int x, int y) {
	DrawEnergy(player, level, x, y);
	DrawCrystalsCounter(player, level, x, y + 30);
	DrawRounds(level, x, y + 60);
	DrawPlayerPortrait(y, player);
}
void DrawEnergy(Player* player, Level* level, int x, int y) {
	DrawRectangleLinesEx((Rectangle) {x, y, windowWidth/6, 24}, 5.0F, BLACK);
	DrawRectangle(x+5, y+5, (windowWidth/6 - 5.0 * 2) * player->energy / level->maxEnergy, 24 - 5 - 5, YELLOW);
	DrawText(TextFormat("ENERGIA: %d", player->energy), x + 30 + windowWidth/6, y, 20, BLACK);
}
void DrawCrystalsCounter(Player* player, Level* level, int x, int y) {
	DrawText(TextFormat("CRISTAIS: %d/%d", player->crystals, level->minCrystals), x, y, 20, BLACK);
}

void DrawRounds(Level * level, int x, int y){
	DrawText(TextFormat("Turnos: %d", level->round), x, y, 20, BLACK);
}

void DrawRestart(void) {
	DrawText("Reiniciar [R]", 10, GetScreenHeight() - 30, 20, BLACK);
}

void verifyKeyboardScreen(void) {
	if (IsKeyPressed(KEY_R)) {
		confirmingrestart = 1;
	}
}

// void DrawRestartScreen(void) {
// 	int cx = GetScreenWidth() / 2;
// 	int cy = GetScreenHeight() / 2;

// 	DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(GRAY, 0.6f));                   // fundo translucido
// 	DrawRectangleRec((Rectangle){cx - 4*tile, cy - 2*tile, 8*tile, 4*tile}, RAYWHITE);
// 	DrawRectangleLinesEx((Rectangle) {cx - 4*tile, cy - 2*tile, 8*tile, 4*tile}, 5.0F, BLACK);
// 	DrawRectangleRec((Rectangle){cx - 7*tile/2, cy + tile/2, 3*tile, tile}, LIGHTGRAY);
// 	DrawRectangleLinesEx((Rectangle) {cx - 7*tile/2, cy + tile/2, 3*tile, tile}, 5.0F, BLACK);
// 	DrawRectangleRec((Rectangle){cx + tile/2, cy + tile/2, 3*tile, tile}, LIGHTGRAY);
// 	DrawRectangleLinesEx((Rectangle) {cx + tile/2, cy + tile/2, 3*tile, tile}, 5.0F, BLACK);

// 	DrawText("Reiniciar a fase?", cx - MeasureText("Reiniciar a fase?", 30) / 2, (int)(cy - 3*tile/2), 30, BLACK);
// 	DrawText("Sim [S]", (int)(cx - 2*tile - MeasureText("Sim [S]", 20) / 2), (int)(cy + tile/2 + (tile - 20)/2), 20, BLACK);
// 	DrawText("Nao [N]", (int)(cx + 2*tile - MeasureText("Nao [N]", 20) / 2), (int)(cy + tile/2 + (tile - 20)/2), 20, BLACK);
// }

void DrawPlayerEffects(Player* player, Level* level, bool* isPlayerInvisible) {
	if(hasPlayerEffect(player, "blindness")) {
		DrawBlindness(level->map->width, level->map->height, player->x, player->y, player->positionPixel);
	}

	if(hasPlayerEffect(player, "invisibility")) {
		*isPlayerInvisible = true;
	}
}

void finishGame() {
	currentScreenGameplay = SCREEN_GAMEPLAY_END;
}

void DrawEndStats(Player* player, Rectangle endPanel) {
	int panelWidth = endPanel.width/1.2;
	int panelHeight = (float)((float)statsPanelTex.height/(float)statsPanelTex.width) * panelWidth;
	int panelX = windowWidth/2 - panelWidth/2;
	//int panelY = endPanel.y + endPanel.height/10;
	int panelY = windowHeight/2 - panelHeight/2 - endPanel.height/5.7;

	Rectangle source = { 0, 0, (float)statsPanelTex.width, (float)statsPanelTex.height };
    Rectangle dest   = { (float) panelX, (float) panelY, (float) panelWidth, panelHeight };
    DrawTexturePro(statsPanelTex, source, dest, (Vector2){ 0, 0 }, 0.0f, WHITE);
}

void DrawEndPanel(Player* player, bool win) {
	Texture2D tex = win ? victoryPanelTex : defeatPanelTex;

	float panelWidth = windowWidth/1.35;
	float panelHeight = (float)((float)tex.height/(float)tex.width) * panelWidth;
	float panelX = windowWidth/2 - panelWidth/2;
	float panelY = windowHeight/2 - panelHeight/2;


	Rectangle source = { 0, 0, (float)tex.width, (float)tex.height };
    Rectangle dest   = { panelX, panelY, panelWidth, panelHeight };
    DrawTexturePro(tex, source, dest, (Vector2){ 0, 0 }, 0.0f, WHITE);

	if(win){
		updateButton(endGameplayScreenButtons[0], (Rectangle) {defaultCenterButtonX - defaultButtonSize.x - defaultButtonGap, buttonEndGameplayScreenY, defaultButtonSize.x, defaultButtonSize.y});
		updateButton(endGameplayScreenButtons[1], (Rectangle) {defaultCenterButtonX, buttonEndGameplayScreenY, defaultButtonSize.x, defaultButtonSize.y});
		updateButton(endGameplayScreenButtons[2], (Rectangle) {defaultCenterButtonX + defaultButtonSize.x + defaultButtonGap, buttonEndGameplayScreenY, defaultButtonSize.x, defaultButtonSize.y});
	} else {
		updateButton(endGameplayScreenButtons[0], (Rectangle) {defaultCenterButtonX - defaultButtonSize.x/2 - defaultButtonGap/2, buttonEndGameplayScreenY, defaultButtonSize.x, defaultButtonSize.y});
		updateButton(endGameplayScreenButtons[1], (Rectangle) {defaultCenterButtonX + defaultButtonSize.x/2 + defaultButtonGap/2, buttonEndGameplayScreenY, defaultButtonSize.x, defaultButtonSize.y});
		updateButton(endGameplayScreenButtons[2], (Rectangle) {0, 0, 0, 0});
	}

	DrawEndStats(player, (Rectangle) {panelX, panelY, panelWidth, panelHeight});

	
	for(int i = 0; i < countEndGameplayScreenButtons; i++) {
		DrawButton(endGameplayScreenButtons[i]);
	}
}



void DrawEndScreen(Player* player, Level* level) {
	DrawBackgroundDarkFilter();
	DrawEndPanel(player, playerWinLevel(player, level));
}

void DrawPausePanel() {
	int panelWidth = windowWidth/1.6;
	int panelHeight = (float)((float)pausePanelTex.height/(float)pausePanelTex.width) * panelWidth;
	int panelX = windowWidth/2 - panelWidth/2;
	int panelY = windowHeight/2 - panelHeight/2;

	Rectangle source = { 0, 0, (float)pausePanelTex.width, (float)pausePanelTex.height };
    Rectangle dest   = { (float) panelX, (float) panelY, (float) panelWidth, (float)((float)pausePanelTex.height/(float)pausePanelTex.width) * panelWidth };
    DrawTexturePro(pausePanelTex, source, dest, (Vector2){ 0, 0 }, 0.0f, WHITE);

	updateButton(pauseGameplayScreenButtons[0], (Rectangle) {defaultCenterButtonX, defaultCenterButtonY - 2*defaultButtonGap - defaultButtonSize.y + windowHeight/30, defaultButtonSize.x, defaultButtonSize.y});
	updateButton(pauseGameplayScreenButtons[1], (Rectangle) {defaultCenterButtonX, defaultCenterButtonY + windowHeight/30, defaultButtonSize.x, defaultButtonSize.y});
	updateButton(pauseGameplayScreenButtons[2], (Rectangle) {defaultCenterButtonX, defaultCenterButtonY + 2*defaultButtonGap + defaultButtonSize.y + windowHeight/30, defaultButtonSize.x, defaultButtonSize.y});

	for(int i = 0; i < countPauseGameplayScreenButtons; i++) {
		DrawButton(pauseGameplayScreenButtons[i]);
	}
}

void DrawPauseScreen() {
	DrawBackgroundDarkFilter();
	DrawPausePanel();
}

void backToGameplay() {
	currentScreenGameplay = SCREEN_GAMEPLAY_GAMEPLAY;
}

void verifyKeyboardPause() {
	if(IsKeyPressed(KEY_ESCAPE)) {
		backToGameplay();
	}
}

void verifyKeyboardGameplay(Player* player, Map* map) {
    if (IsKeyPressed(player->controlKeys->keyDown)){
        movePlayer('y', 1, map, player);
        player->direction = DIR_DOWN;
    }
    if (IsKeyPressed(player->controlKeys->keyUp)){
        movePlayer('y', -1, map, player);
        player->direction = DIR_UP;
    }
    if (IsKeyPressed(player->controlKeys->keyRight)){
        movePlayer('x', 1, map, player);
        player->direction = DIR_RIGHT;
    }
    if (IsKeyPressed(player->controlKeys->keyLeft)){
        movePlayer('x', -1, map, player);
        player->direction = DIR_LEFT;
    }  
	if (IsKeyPressed(KEY_ESCAPE)){
        currentScreenGameplay = SCREEN_GAMEPLAY_PAUSE;
    }  
}

void DrawPlayerPortrait(int headerY, Player* player) {

    bool isBlind = hasPlayerEffect(player, "blindness");
    bool isInvisible = hasPlayerEffect(player, "invisibility");

    float widthPortrait = windowWidth / 10;
    float heightPortrait = (playerPortraitTex.height / playerPortraitTex.width) * widthPortrait;

    Texture2D tex = playerPortraitTex;
    if (isBlind && isInvisible){
        tex = playerPortraitBlindInvisibleTex;
    }
    else if (isBlind){
        tex = playerPortraitBlindTex;
    }
    else if (isInvisible){
        tex = playerPortraitInvisibleTex;
    }
    Rectangle source = { 0, 0, (float)playerPortraitTex.width, (float)playerPortraitTex.height };

    Rectangle dest   = { windowWidth / 2 - widthPortrait/ 2,  headerY, widthPortrait , heightPortrait};


    DrawTexturePro(tex, source, dest, (Vector2){ 0, 0 }, 0.0f, WHITE);
}


void DrawGameplayScreen(Level* level, Player* player) {
	int oldX = player->x;
	int oldY = player->y;
	bool isFinishLineOpened = false;

	int panelWidth = windowWidth/1.2;
	int panelHeight = (float)((float)gameplayPanelTex.height/(float)gameplayPanelTex.width) * panelWidth;
	int panelX = windowWidth/2 - panelWidth/2;
	int panelY = windowHeight/2 - panelHeight/2;

	int panelInlinePadding = panelWidth/((float)gameplayPanelTex.width/34);  // o numero é o padding em pixels na imagem em tamanho bruto
	int panelBlockPadding = panelHeight/((float)gameplayPanelTex.height/50);	// o numero é o padding em pixels na imagem em tamanho bruto

	int headerX = panelX + panelInlinePadding;
	int headerY = panelY + panelBlockPadding;

	int mapY = headerY + 76 + 50;	// o segundo numero é o espaco entre a terceira linha do header e o mapa
	int mapWidth = panelHeight - (mapY - panelY) - panelBlockPadding;

	bool isPlayerInvisible = false;

	

	if (!confirmingrestart){
		
	}
	
	if (player->x != oldX || player->y != oldY) {
		level->round++;	
	}
	DrawBackground(1);
	DrawBackgroundDarkFilter();

	DrawGameplayPanel(panelX, panelY, panelWidth);

	DrawHeader(player, level, headerX, headerY);

	updateMapElements(level, player, &isFinishLineOpened);

	DrawMap(level->map, isFinishLineOpened, mapWidth, mapY);
	updatePlayer(player);
	
	
	DrawRestart();

	DrawPlayerEffects(player, level, &isPlayerInvisible);

	if(!isPlayerInvisible) {
		DrawPlayer(player);
	}

	switch (currentScreenGameplay) {
		case SCREEN_GAMEPLAY_END:
			DrawEndScreen(player, level);
			verifyMouseButtons(endGameplayScreenButtons, countEndGameplayScreenButtons);
			break;
		case SCREEN_GAMEPLAY_PAUSE:
			DrawPauseScreen();
			verifyMouseButtons(pauseGameplayScreenButtons, countPauseGameplayScreenButtons);
			verifyKeyboardPause();
			break;
		case SCREEN_GAMEPLAY_CONFIRM_RESTART:
			verifyKeyboardScreen();
			break;
		case SCREEN_GAMEPLAY_GAMEPLAY:
			verifyKeyboardGameplay(player, level->map);
			break;	
	}

	// if (confirmingrestart){
	// 	DrawRestartScreen();
	// 	if (IsKeyPressed(KEY_S)){
	// 		restartRequested = 1;
	// 		confirmingrestart = 0;
	// 	}
	// 	if (IsKeyPressed(KEY_N)){
	// 		confirmingrestart = 0;
	// 	}
	// }
}


