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



void DrawEnergy(Player* player, Level* level, Rectangle rec) {
	float padding = rec.height * 0.15f;
	float gap = padding;
	float lineThink = rec.width * 0.007f;

	

	Rectangle sourceIcon = { 0, 0, (float)energyIconTex.width, (float)energyIconTex.height };
	Rectangle destIcon = {rec.x + padding, rec.y + padding, ((float)energyIconTex.width/(float)energyIconTex.height)*rec.height - 2*padding, rec.height - 2*padding};
	DrawTexturePro(energyIconTex, sourceIcon, destIcon, (Vector2){ 0, 0 }, 0.0f, WHITE);

	Rectangle energyBarAndNumber = {destIcon.x + destIcon.width + gap, rec.y + padding, (rec.x + rec.width - padding) - (destIcon.x + destIcon.width + gap), rec.height - 2*padding};
	


	Rectangle outlineBar = {energyBarAndNumber.x, energyBarAndNumber.y, energyBarAndNumber.width, rec.height * 0.2f };
	Rectangle backgroundBar = {outlineBar.x + lineThink, outlineBar.y + lineThink, outlineBar.width - 2*lineThink, outlineBar.height - 2*lineThink};
	Rectangle yellowBar = {outlineBar.x + lineThink, outlineBar.y + lineThink, (outlineBar.width - 2*lineThink) * (float)((float)player->energy / (float)level->maxEnergy), outlineBar.height - 2*lineThink};
	
	const char* energyText = TextFormat("%d/%d", player->energy, level->maxEnergy);
	float fontSize = CalculateFontSizeByHeight(fontDefault, energyText, (energyBarAndNumber.y + energyBarAndNumber.height) - (outlineBar.y + outlineBar.height) - padding);
	float spacing = fontSize/15.0f;


	Vector2 textSize = MeasureTextEx(fontDefault, energyText, fontSize, spacing);

	DrawRectangleLinesEx(outlineBar, lineThink, DARK_BROWN_PANELS);
	DrawRectangleRec(backgroundBar, BROWN_PANELS);
	DrawRectangleRec(yellowBar, YELLOW_ENERGY);

	DrawTextEx(fontDefault, energyText, (Vector2) {(energyBarAndNumber.x + energyBarAndNumber.width/2) - (textSize.x/2), outlineBar.y + outlineBar.height + padding}, fontSize, spacing, TEXT_COLOR);
}

void DrawRounds(int rounds, Rectangle rec){
	float padding = rec.height * 0.15f;

	float textFontSize = CalculateFontSizeByHeight(fontDefault, "TURNOS", (rec.height - 2*padding) * 0.25);
	float textSpacing = textFontSize/15.0f;

	Vector2 textSize = MeasureTextEx(fontDefault, "TURNOS", textFontSize, textSpacing);

	float numberFontSize = CalculateFontSizeByHeight(fontDefault, "TURNOS", (rec.height - 2*padding) * 0.75 - padding);
	float numberSpacing = numberFontSize/15.0f;
	const char* numberStr = TextFormat("%d", rounds); 

	Vector2 numberSize = MeasureTextEx(fontDefault, numberStr, numberFontSize, numberSpacing);

	DrawTextEx(fontDefault, "TURNOS", (Vector2) {(rec.x + rec.width/2) - textSize.x/2, rec.y + padding}, textFontSize, textSpacing, TEXT_COLOR);
	DrawTextEx(fontDefault, numberStr, (Vector2) {(rec.x + rec.width/2) - numberSize.x/2, rec.y + 2*padding + textSize.y}, numberFontSize, numberSpacing, TEXT_COLOR);
}
void DrawPlayerPortrait(Player* player, Rectangle rec) {
	int padding = rec.height * 0.075f;

    bool isBlind = hasPlayerEffect(player, "blindness");
    bool isInvisible = hasPlayerEffect(player, "invisibility");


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

    Rectangle dest   = { rec.x + rec.width/2 - ((float)((float)playerPortraitTex.width/(float)playerPortraitTex.height) * (rec.height - 2*padding))/2, rec.y + padding, (float)((float)playerPortraitTex.width/(float)playerPortraitTex.height) * (rec.height - 2*padding), rec.height - 2*padding};


    DrawTexturePro(tex, source, dest, (Vector2){ 0, 0 }, 0.0f, WHITE);
}
void DrawCrystalsCounter(Player* player, Level* level, Rectangle rec) {
	float padding = rec.height * 0.15f;
	float gap = padding;

	

	Rectangle sourceIcon = { 0, 0, (float)crystalIconTex.width, (float)crystalIconTex.height };
	Rectangle destIcon = {rec.x + padding, rec.y + padding, ((float)crystalIconTex.width/(float)crystalIconTex.height)*rec.height - 2*padding, rec.height - 2*padding};
	DrawTexturePro(crystalIconTex, sourceIcon, destIcon, (Vector2){ 0, 0 }, 0.0f, WHITE);

	Rectangle crystalNumber = {destIcon.x + destIcon.width, rec.y + 1.5*padding, (rec.x + rec.width - padding) - (destIcon.x + destIcon.width + gap), rec.height - 3*padding};
	
	const char* crystalText = TextFormat("%d/%d", player->crystals, level->minCrystals);
	float fontSize = CalculateFontSizeByHeight(fontDefault, crystalText, crystalNumber.height);
	float spacing = fontSize/15.0f;


	Vector2 textSize = MeasureTextEx(fontDefault, crystalText, fontSize, spacing);

	DrawTextEx(fontDefault, crystalText, (Vector2) {(crystalNumber.x + crystalNumber.width/2) - (textSize.x/2), crystalNumber.y}, fontSize, spacing, TEXT_COLOR);
}

void DrawHeader(Player* player, Level* level, Rectangle headerRec) {

	Rectangle source = { 0, 0, (float)statsPanelTex.width, (float)statsPanelTex.height };
    Rectangle dest = headerRec;
    DrawTexturePro(statsPanelTex, source, dest, (Vector2){ 0, 0 }, 0.0f, WHITE);

	float paddingInline = 32.0f/(float)statsPanelTex.width * headerRec.width;
	float paddingBlock = 32.0f/(float)statsPanelTex.height * headerRec.height;
	float gap = 24.0f/(float)statsPanelTex.width * headerRec.width;

	Rectangle rec1 = {headerRec.x + paddingInline, headerRec.y + paddingBlock, 252.0f/(float)statsPanelTex.width * headerRec.width, headerRec.height - 2*paddingBlock};
	Rectangle rec2 = {rec1.x + rec1.width + gap, headerRec.y + paddingBlock, 114.0f/(float)statsPanelTex.width * headerRec.width, headerRec.height - 2*paddingBlock};
	Rectangle rec3 = {rec2.x + rec2.width + gap, headerRec.y + paddingBlock, 114.0f/(float)statsPanelTex.width * headerRec.width, headerRec.height - 2*paddingBlock};
	Rectangle rec4 = {rec3.x + rec3.width + gap, headerRec.y + paddingBlock, 252.0f/(float)statsPanelTex.width * headerRec.width, headerRec.height - 2*paddingBlock};

	
	DrawEnergy(player, level, rec1);
	DrawRounds(level->round, rec2);
	DrawPlayerPortrait(player, rec3);
	DrawCrystalsCounter(player, level, rec4);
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

void DrawEnergyEndStatsPanel(int playerEnergy, int maxEnergy, Rectangle rec, bool win) {
	float padding = rec.height * 0.05f;
	float gap = padding;

	Rectangle sourceIcon = { 0, 0, (float)energyIconTex.width, (float)energyIconTex.height };
	Rectangle destIcon = {rec.x + rec.width/2 - (((float)energyIconTex.width/(float)energyIconTex.height)*(rec.height/2))/2, rec.y + padding, ((float)energyIconTex.width/(float)energyIconTex.height)*(rec.height/2), rec.height/2};
	DrawTexturePro(energyIconTex, sourceIcon, destIcon, (Vector2){ 0, 0 }, 0.0f, WHITE);

	const char* energyText = TextFormat("%d/%d", playerEnergy, maxEnergy);
	float fontSizeBasedHeight = CalculateFontSizeByHeight(fontDefault, energyText, rec.height - 2*padding - gap - destIcon.height);
	float fontSizeBasedWidth = CalculateFontSizeByWidth(fontDefault, energyText, rec.width - 2*padding);

	float fontSize = min_float(fontSizeBasedHeight, fontSizeBasedWidth);
	float spacing = fontSize/15.0f;

	Vector2 textSize = MeasureTextEx(fontDefault, energyText, fontSize, spacing);

	Color textColor = win ? TEXT_COLOR_HOVER : TEXT_COLOR;

	DrawTextEx(fontDefault, energyText, (Vector2) {rec.x + rec.width/2 - textSize.x/2, rec.y + padding + destIcon.height + gap + (rec.height - 2*padding - destIcon.height - gap)/2 - textSize.y/2}, fontSize, spacing, textColor);
}

void DrawCrystalsEndStatsPanel(int playerCrystals, int minCrystals, Rectangle rec, bool win) {
	float padding = rec.height * 0.05f;
	float gap = padding;

	Rectangle sourceIcon = { 0, 0, (float)crystalIconTex.width, (float)crystalIconTex.height };
	Rectangle destIcon = {rec.x + rec.width/2 - (((float)crystalIconTex.width/(float)crystalIconTex.height)*(rec.height/2))/2, rec.y + padding, ((float)crystalIconTex.width/(float)crystalIconTex.height)*(rec.height/2), rec.height/2};
	DrawTexturePro(crystalIconTex, sourceIcon, destIcon, (Vector2){ 0, 0 }, 0.0f, WHITE);

	const char* crystalText = TextFormat("%d/%d", playerCrystals, minCrystals);
	float fontSizeBasedHeight = CalculateFontSizeByHeight(fontDefault, crystalText, rec.height - 2*padding - gap - destIcon.height);
	float fontSizeBasedWidth = CalculateFontSizeByWidth(fontDefault, crystalText, rec.width - 2*padding);

	float fontSize = min_float(fontSizeBasedHeight, fontSizeBasedWidth);
	float spacing = fontSize/15.0f;

	Vector2 textSize = MeasureTextEx(fontDefault, crystalText, fontSize, spacing);

	Color textColor = win ? TEXT_COLOR_HOVER : TEXT_COLOR;

	DrawTextEx(fontDefault, crystalText, (Vector2) {rec.x + rec.width/2 - textSize.x/2, rec.y + padding + destIcon.height + gap + (rec.height - 2*padding - destIcon.height - gap)/2 - textSize.y/2}, fontSize, spacing, textColor);
}

void DrawRoundsEndStatsPanel(int rounds, Rectangle rec, bool win) {
	float padding = rec.height * 0.05f;
	float gap = padding;

	Rectangle sourceIcon = { 0, 0, (float)roundIconTex.width, (float)roundIconTex.height };
	Rectangle destIcon = {rec.x + rec.width/2 - (((float)roundIconTex.width/(float)roundIconTex.height)*(rec.height/2))/2, rec.y + padding, ((float)roundIconTex.width/(float)roundIconTex.height)*(rec.height/2), rec.height/2};
	DrawTexturePro(roundIconTex, sourceIcon, destIcon, (Vector2){ 0, 0 }, 0.0f, WHITE);

	const char* roundText = TextFormat("%d", rounds);
	float fontSizeBasedHeight = CalculateFontSizeByHeight(fontDefault, roundText, rec.height - 2*padding - gap - destIcon.height);
	float fontSizeBasedWidth = CalculateFontSizeByWidth(fontDefault, roundText, rec.width - 2*padding);

	float fontSize = min_float(fontSizeBasedHeight, fontSizeBasedWidth);
	float spacing = fontSize/15.0f;

	Vector2 textSize = MeasureTextEx(fontDefault, roundText, fontSize, spacing);

	Color textColor = win ? TEXT_COLOR_HOVER : TEXT_COLOR;

	DrawTextEx(fontDefault, roundText, (Vector2) {rec.x + rec.width/2 - textSize.x/2, rec.y + padding + destIcon.height + gap + (rec.height - 2*padding - destIcon.height - gap)/2 - textSize.y/2}, fontSize, spacing, textColor);
}

void DrawEndStats(Player* player, Level* level, Rectangle rec, bool win) {
	Texture2D endStatsPanelTex;
	if (win) {
		endStatsPanelTex = statsPanelVictoryTex;
	} else {
		endStatsPanelTex = statsPanelDefeatTex;
	}
	
	// float endPanelPaddingBlock = endPanel.height*((96.0f + 8.0f)/424.0f);
	//  endPanelPaddingInline = endPanel.width*((40.0f + 8.0f)/520.0f);

	// Rectangle endStatsPanelRec = {endPanel.x + endPanelPaddingInline, endPanel.y + endPanelPaddingBlock, endPanel.width - 2*endPanelPaddingInline, (float)((float)endStatsPanelTex.height/(float)endStatsPanelTex.width) * (endPanel.width - 2*endPanelPaddingInline)};
	Rectangle source = { 0, 0, (float)endStatsPanelTex.width, (float)endStatsPanelTex.height };
    Rectangle dest = rec;

    DrawTexturePro(endStatsPanelTex, source, dest, (Vector2){ 0, 0 }, 0.0f, WHITE);

	float gap = rec.width*(18.0f / 424.0f);
	float endStatsPanelPaddingBlock = rec.height*(30.0f / 160.0f);
	float endStatsPanelPaddingInline = rec.width*(32.0f / 424.0f);

	float recsWidth = rec.width*(108.0f / 424.0f);
	float recsHeight = rec.height*(100.0f / 160.0f);

	float recsY = rec.y + endStatsPanelPaddingBlock;

	Rectangle rec1 = {rec.x + endStatsPanelPaddingInline, recsY, recsWidth, recsHeight};
	Rectangle rec2 = {rec1.x + rec1.width + gap, recsY, recsWidth, recsHeight};
	Rectangle rec3 = {rec2.x + rec2.width + gap, recsY, recsWidth, recsHeight};

	DrawEnergyEndStatsPanel(player->energy, level->maxEnergy, rec1, win);
	DrawCrystalsEndStatsPanel(player->crystals, level->minCrystals, rec2, win);
	DrawRoundsEndStatsPanel(level->round, rec3, win);

}

void DrawTextReason(Rectangle rec, char* reason, bool win) {
	float textPaddingBlock = rec.height * 0.2f;
	float textPaddingInline = rec.width * 0.025f;
	
	float fontSizeBasedHeight = CalculateFontSizeByHeight(fontDefault, reason, rec.height - 2*textPaddingBlock);
	float fontSizeBasedWidth = CalculateFontSizeByWidth(fontDefault, reason, rec.width - textPaddingInline);

	float fontSize = min_float(fontSizeBasedHeight, fontSizeBasedWidth);
	float spacing = fontSize/15.0f;

	Vector2 textSize = MeasureTextEx(fontDefault, reason, fontSize, spacing);

	Color textColor = win ? TEXT_COLOR_HOVER : TEXT_COLOR;

	DrawTextEx(fontDefault, reason, (Vector2) {rec.x + rec.width/2 - textSize.x/2, rec.y + rec.height/2 - textSize.y/2}, fontSize, spacing, textColor);
}

void DrawEndPanel(Player* player, Level* level, bool win) {
	Texture2D tex = win ? victoryPanelTex : defeatPanelTex;
	
	Rectangle panelRecBasedWidth = {windowWidth/2 - (windowWidth/1.35)/2, windowHeight/2 - ((float)((float)tex.height/(float)tex.width) * (windowWidth/1.35))/2, windowWidth/1.35, (float)((float)tex.height/(float)tex.width) * (windowWidth/1.35)};
	Rectangle panelRecBasedHeight = {windowWidth/2 - ((float)((float)tex.width/(float)tex.height) * (windowHeight/1.35))/2, windowHeight/2 - (windowHeight/1.35)/2, (float)((float)tex.width/(float)tex.height) * (windowHeight/1.35), windowHeight/1.35};
	Rectangle panelRec;
	if (panelRecBasedHeight.width < panelRecBasedWidth.width) {
		panelRec = panelRecBasedHeight;
	} else {
		panelRec = panelRecBasedWidth;
	}
	
	Rectangle source = { 0, 0, (float)tex.width, (float)tex.height };
    Rectangle dest   = panelRec;
    DrawTexturePro(tex, source, dest, (Vector2){ 0, 0 }, 0.0f, WHITE);



	float endPanelPaddingTop = panelRec.height*((96.0f + 8.0f)/424.0f);
	float endPanelPaddingBottom = panelRec.height*((40.0f + 8.0f)/424.0f);
	float endPanelPaddingInline = panelRec.width*((40.0f + 8.0f)/520.0f);

	Rectangle usefulRec = {panelRec.x + endPanelPaddingInline, panelRec.y + endPanelPaddingTop, panelRec.width - 2*endPanelPaddingInline, panelRec.height - endPanelPaddingTop - endPanelPaddingBottom};

	float gap = usefulRec.height * 0.025f;
	Rectangle rec1 = {usefulRec.x, usefulRec.y, usefulRec.width, usefulRec.height * 0.15f};
	Rectangle rec2 = {usefulRec.x, rec1.y + rec1.height + gap, usefulRec.width, (float)((float)statsPanelVictoryTex.height/(float)statsPanelVictoryTex.width) * usefulRec.width};
	Rectangle rec3 = {usefulRec.x, rec2.y + rec2.height + gap, usefulRec.width, usefulRec.height - rec1.height - 2*gap - rec2.height};

	DrawTextReason(rec1, level->endReason, win);
	
	DrawEndStats(player, level, rec2, win);
	
	float paddingInline = rec3.width*0.025f;
	float widthUnit = (float)(rec3.width - 2*paddingInline)/10.0f;

	float buttonsWidth = 3.0f * widthUnit;
	float buttonsHeight = (float)((float)buttonLightTex.height/(float)buttonLightTex.width)*buttonsWidth;
	float buttonsY = rec3.y + rec3.height/2 - buttonsHeight/2;

	if(win){
		updateButton(endGameplayScreenButtons[0], (Rectangle) {rec3.x + paddingInline + 0.3f*widthUnit, buttonsY, buttonsWidth, buttonsHeight});
		updateButton(endGameplayScreenButtons[1], (Rectangle) {rec3.x + rec3.width/2 - buttonsWidth/2, buttonsY, buttonsWidth, buttonsHeight});
		updateButton(endGameplayScreenButtons[2], (Rectangle) {rec3.x + rec3.width - paddingInline - 0.3f*widthUnit - buttonsWidth, buttonsY, buttonsWidth, buttonsHeight});
	} else {
		updateButton(endGameplayScreenButtons[0], (Rectangle) {rec3.x + paddingInline + 1.5f*widthUnit, buttonsY, buttonsWidth, buttonsHeight});
		updateButton(endGameplayScreenButtons[1], (Rectangle) {rec3.x + rec3.width - paddingInline - 1.5f*widthUnit - buttonsWidth, buttonsY, buttonsWidth, buttonsHeight});
		updateButton(endGameplayScreenButtons[2], (Rectangle) {0, 0, 0, 0});
	}

	
	Texture2D* buttonsTex;
	Texture2D* buttonsHoverTex;

	if(win) {
		buttonsTex = &buttonLightTex;
		buttonsHoverTex = &buttonLightHoverTex;
	} else {
		buttonsTex = &buttonDarkTex;
		buttonsHoverTex = &buttonDarkHoverTex;
	}
	
	for(int i = 0; i < countEndGameplayScreenButtons; i++) {
		DrawButton(endGameplayScreenButtons[i], buttonsTex, buttonsHoverTex);
	}
}



void DrawEndScreen(Player* player, Level* level) {
	DrawBackgroundDarkFilter();
	DrawEndPanel(player, level, playerWinLevel(player, level));
}

void DrawPausePanel() {

	Rectangle panelRecBasedWidth = {windowWidth/2 - (windowWidth/1.6)/2, windowHeight/2 - ((float)((float)pausePanelTex.height/(float)pausePanelTex.width) * (windowWidth/1.6))/2, windowWidth/1.6, (float)((float)pausePanelTex.height/(float)pausePanelTex.width) * (windowWidth/1.6)};
	Rectangle panelRecBasedHeight = {windowWidth/2 - ((float)((float)pausePanelTex.width/(float)pausePanelTex.height) * (windowHeight/1.6))/2, windowHeight/2 - (windowHeight/1.6)/2, (float)((float)pausePanelTex.width/(float)pausePanelTex.height) * (windowHeight/1.6), windowHeight/1.6};
	Rectangle panelRec;
	if (panelRecBasedHeight.width < panelRecBasedWidth.width) {
		panelRec = panelRecBasedHeight;
	} else {
		panelRec = panelRecBasedWidth;
	}

	Rectangle source = { 0, 0, (float)pausePanelTex.width, (float)pausePanelTex.height };
    Rectangle dest   = panelRec;
    DrawTexturePro(pausePanelTex, source, dest, (Vector2){ 0, 0 }, 0.0f, WHITE);

	float paddingTop = panelRec.height*0.226f;
	float paddingBottom = panelRec.height*0.095f;

	float panelRecUsefulHeight = panelRec.height - paddingTop - paddingBottom;

	float heightUnit = panelRecUsefulHeight/10.0f;

	float buttonsHeight = 1.65f * heightUnit;
	float buttonsWidth = (float)((float)buttonLightTex.width/(float)buttonLightTex.height)*buttonsHeight;
	float buttonsX = panelRec.x + panelRec.width/2.0f - buttonsWidth/2;


	updateButton(pauseGameplayScreenButtons[0], (Rectangle) {buttonsX, panelRec.y + paddingTop + 1.5f*heightUnit, buttonsWidth, buttonsHeight});
	updateButton(pauseGameplayScreenButtons[1], (Rectangle) {buttonsX, panelRec.y + paddingTop + panelRecUsefulHeight/2.0f - buttonsHeight/2.0f, buttonsWidth, buttonsHeight});
	updateButton(pauseGameplayScreenButtons[2], (Rectangle) {buttonsX, panelRec.y + panelRec.height - paddingBottom -  1.5f*heightUnit - buttonsHeight, buttonsWidth, buttonsHeight});

	for(int i = 0; i < countPauseGameplayScreenButtons; i++) {
		DrawButton(pauseGameplayScreenButtons[i], &buttonLightTex, &buttonLightHoverTex);
	}
}

void DrawPauseScreen() {
	DrawBackgroundDarkFilter();
	DrawPausePanel();
}

void DrawMessage(char* message, Rectangle gameplayPanelRec, float paddingBlockGameplayPanel) {
	float panelFrame = (float)(20.0f/772.0f) * gameplayPanelRec.height;
	float usefulHeight = paddingBlockGameplayPanel - panelFrame;
	float textPaddingBlock = 0.2f * usefulHeight;
	float targetHeight = usefulHeight - 2*textPaddingBlock;
	float fontSize = CalculateFontSizeByHeight(fontDefault, message, targetHeight);
	float spacing = fontSize / 15.0f;

	Vector2 textSize = MeasureTextEx(fontDefault, message, fontSize, spacing);

	DrawTextEx(fontDefault, message, (Vector2) {gameplayPanelRec.x + gameplayPanelRec.width/2 - textSize.x/2, gameplayPanelRec.y + gameplayPanelRec.height - panelFrame - textPaddingBlock - targetHeight}, fontSize, spacing, TEXT_COLOR);
}

void backToGameplay() {
	currentScreenGameplay = SCREEN_GAMEPLAY_GAMEPLAY;
}

void verifyKeyboardPause() {
	if(IsKeyPressed(KEY_ESCAPE)) {
		backToGameplay();
	}
}

void verifyKeyboardGameplay(Player* player, Level* level) {
    if (IsKeyPressed(player->controlKeys->keyDown)){
        movePlayer('y', 1, level, player);
        player->direction = 'd';
    }
    if (IsKeyPressed(player->controlKeys->keyUp)){
        movePlayer('y', -1, level, player);
        player->direction = 'u';
    }
    if (IsKeyPressed(player->controlKeys->keyRight)){
        movePlayer('x', 1, level, player);
        player->direction = 'r';
    }
    if (IsKeyPressed(player->controlKeys->keyLeft)){
        movePlayer('x', -1, level, player);
        player->direction = 'l';
    }  
	if (IsKeyPressed(KEY_ESCAPE)){
        currentScreenGameplay = SCREEN_GAMEPLAY_PAUSE;
    }  
	if (IsKeyPressed(KEY_R)){
        playSameLevel();
    }  
	if (IsKeyPressed(KEY_G)) {
		giveUp();
	}
}


void DrawGameplayScreen(Level* level, Player* player) {
	bool isFinishLineOpened = false;
	

	Rectangle panelRecBasedWidth = {windowWidth/2 - (windowWidth/1.2)/2, windowHeight/2 - ((float)((float)gameplayPanelTex.height/(float)gameplayPanelTex.width) * (windowWidth/1.2))/2, windowWidth/1.2, (float)((float)gameplayPanelTex.height/(float)gameplayPanelTex.width) * (windowWidth/1.2)};
	Rectangle panelRecBasedHeight = {windowWidth/2 - ((float)((float)gameplayPanelTex.width/(float)gameplayPanelTex.height) * (windowHeight/1.2))/2, windowHeight/2 - (windowHeight/1.2)/2, (float)((float)gameplayPanelTex.width/(float)gameplayPanelTex.height) * (windowHeight/1.2), windowHeight/1.2};
	Rectangle panelRec;
	if (panelRecBasedHeight.width < panelRecBasedWidth.width) {
		panelRec = panelRecBasedHeight;
	} else {
		panelRec = panelRecBasedWidth;
	}

	float panelInlinePadding = panelRec.width/((float)gameplayPanelTex.width/34.0f);  // o numero é o padding em pixels na imagem em tamanho bruto
	float panelBlockPadding = panelRec.height/((float)gameplayPanelTex.height/50.0f);	// o numero é o padding em pixels na imagem em tamanho bruto

	int headerMapDistance = panelBlockPadding/2; // espaco entre o header e o mapa
	
	Rectangle headerRec = {panelRec.x + panelInlinePadding, panelRec.y + panelBlockPadding, panelRec.width - 2*panelInlinePadding, (panelRec.width - 2*panelInlinePadding) * (float) ((float) statsPanelTex.height / (float) statsPanelTex.width)};

	int mapY = panelRec.y + panelBlockPadding + headerRec.height + headerMapDistance;	
	int mapSize = panelRec.height - (mapY - panelRec.y) - panelBlockPadding;

	

	bool isPlayerInvisible = false;

	

	if (!confirmingrestart){
		
	}
	
	
	DrawBackground((int) (level->numLevel % 3) + 1);
	DrawBackgroundDarkFilter();

	DrawGameplayPanel(panelRec.x, panelRec.y, panelRec.width);

	DrawHeader(player, level, headerRec);

	updateMapElements(level, player, &isFinishLineOpened);

	DrawMap(level->map, isFinishLineOpened, mapSize, mapY);

	DrawMessage(level->currentMessage, panelRec, panelBlockPadding);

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
			verifyKeyboardGameplay(player, level);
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

