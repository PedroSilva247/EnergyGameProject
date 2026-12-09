#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../include/menu_screen.h"
#include "../../include/gameplay_screen.h"
#include "../../include/level.h"
#include "../../include/config.h"
#include "../../include/screen.h"
#include "../../include/menu_screen.h"
#include "../../include/ui.h"
#include "../../include/sound.h"
#include "../../include/effects.h"


Texture2D levelButtonFrameTex;
Texture2D levelButtonFrameHoverTex;
Texture2D backgroundStartTex;
Texture2D backgroundGreenTreesTex;
Texture2D backgroundColorfulTreesTex;
Texture2D backgroundDarkTreesTex;
Texture2D logoTex;
Texture2D buttonLightTex;
Texture2D buttonLightHoverTex;
Texture2D levelsPanelTex;
Texture2D victoryPanelTex;
Texture2D defeatPanelTex;
Texture2D gameplayPanelTex;
Texture2D mapFrameTex;
Texture2D pausePanelTex;
Texture2D playerPortraitTex;
Texture2D playerPortraitBlindTex;
Texture2D playerPortraitInvisibleTex;
Texture2D playerPortraitBlindInvisibleTex;
Texture2D iconBlindnessTex;
Texture2D iconInvisibilityTex;
Texture2D energyIconTex;
Texture2D crystalIconTex;
Texture2D statsPanelTex;
Texture2D statsPanelVictoryTex;
Texture2D statsPanelDefeatTex;
Texture2D roundIconTex;
Texture2D buttonDarkTex;
Texture2D buttonDarkHoverTex;
Texture2D statsPanel;

float defaultCenterButtonX;
float defaultCenterButtonY;
Vector2 defaultButtonSize;
float defaultButtonGap = 20;

float buttonEndGameplayScreenY;


Button* startScreenButtons[10];
int countStartScreenButtons = 0;

Button* endGameplayScreenButtons[10];
int countEndGameplayScreenButtons = 0;

Button* pauseGameplayScreenButtons[10];
int countPauseGameplayScreenButtons = 0;




void LoadUITexturePack() {
    levelButtonFrameTex = LoadTexture("resources/uiTextures/level_button_frame.png");
    SetTextureFilter(levelButtonFrameTex, TEXTURE_FILTER_POINT);

    levelButtonFrameHoverTex = LoadTexture("resources/uiTextures/level_button_frame_hover.png");
    SetTextureFilter(levelButtonFrameTex, TEXTURE_FILTER_POINT);

    backgroundStartTex = LoadTexture("resources/uiTextures/background_start_screen.png");
    SetTextureFilter(backgroundStartTex, TEXTURE_FILTER_POINT);

    backgroundGreenTreesTex = LoadTexture("resources/uiTextures/background_green_trees.png");
    SetTextureFilter(backgroundGreenTreesTex, TEXTURE_FILTER_POINT);

    backgroundColorfulTreesTex = LoadTexture("resources/uiTextures/background_colorful_trees.png");
    SetTextureFilter(backgroundColorfulTreesTex, TEXTURE_FILTER_POINT);

    backgroundDarkTreesTex = LoadTexture("resources/uiTextures/background_dark_trees.png");
    SetTextureFilter(backgroundDarkTreesTex, TEXTURE_FILTER_POINT);

    logoTex = LoadTexture("resources/uiTextures/logo.png");
    SetTextureFilter(logoTex, TEXTURE_FILTER_POINT);

    buttonLightTex = LoadTexture("resources/uiTextures/button_light.png");
    SetTextureFilter(buttonLightTex, TEXTURE_FILTER_POINT);

    buttonLightHoverTex = LoadTexture("resources/uiTextures/button_light_hover.png");
    SetTextureFilter(buttonLightHoverTex, TEXTURE_FILTER_POINT);

    levelsPanelTex = LoadTexture("resources/uiTextures/levels_panel.png");
    SetTextureFilter(levelsPanelTex, TEXTURE_FILTER_POINT);

    victoryPanelTex = LoadTexture("resources/uiTextures/victory_panel.png");
    SetTextureFilter(victoryPanelTex, TEXTURE_FILTER_POINT);

    defeatPanelTex = LoadTexture("resources/uiTextures/defeat_panel.png");
    SetTextureFilter(defeatPanelTex, TEXTURE_FILTER_POINT);

    gameplayPanelTex = LoadTexture("resources/uiTextures/gameplay_panel.png");
    SetTextureFilter(gameplayPanelTex, TEXTURE_FILTER_POINT);

    mapFrameTex = LoadTexture("resources/uiTextures/map_frame.png");
    SetTextureFilter(mapFrameTex, TEXTURE_FILTER_POINT);

    pausePanelTex = LoadTexture("resources/uiTextures/pause_panel.png");
    SetTextureFilter(pausePanelTex, TEXTURE_FILTER_POINT);

    playerPortraitTex = LoadTexture("resources/uiTextures/retrato.png");
    SetTextureFilter(playerPortraitTex, TEXTURE_FILTER_POINT);

    playerPortraitBlindTex = LoadTexture("resources/uiTextures/retrato_vendado.png");
    SetTextureFilter(playerPortraitBlindTex, TEXTURE_FILTER_POINT);

    playerPortraitInvisibleTex = LoadTexture("resources/uiTextures/retrato_invisivel.png");
    SetTextureFilter(playerPortraitInvisibleTex, TEXTURE_FILTER_POINT);

    playerPortraitBlindInvisibleTex = LoadTexture("resources/uiTextures/retrato_vendado_invisivel.png");
    SetTextureFilter(playerPortraitBlindInvisibleTex, TEXTURE_FILTER_POINT);

    iconBlindnessTex = LoadTexture("resources/uiTextures/icone_cegueira.png");
    SetTextureFilter(iconBlindnessTex, TEXTURE_FILTER_POINT);

    iconInvisibilityTex = LoadTexture("resources/uiTextures/icone_invisivel.png");
    SetTextureFilter(iconInvisibilityTex, TEXTURE_FILTER_POINT);

    energyIconTex = LoadTexture("resources/uiTextures/energy_icon.png");
    SetTextureFilter(energyIconTex, TEXTURE_FILTER_POINT);

    crystalIconTex = LoadTexture("resources/uiTextures/crystal_icon.png");
    SetTextureFilter(crystalIconTex, TEXTURE_FILTER_POINT);

    roundIconTex = LoadTexture("resources/uiTextures/round_icon.png");
    SetTextureFilter(roundIconTex, TEXTURE_FILTER_POINT);

    statsPanelVictoryTex = LoadTexture("resources/uiTextures/stats_panel_victory.png");
    SetTextureFilter(statsPanelVictoryTex, TEXTURE_FILTER_POINT);

    statsPanelTex = LoadTexture("resources/uiTextures/stats_panel.png");
    SetTextureFilter(statsPanelTex, TEXTURE_FILTER_POINT);

    statsPanelDefeatTex = LoadTexture("resources/uiTextures/stats_panel_defeat.png");
    SetTextureFilter(statsPanelDefeatTex, TEXTURE_FILTER_POINT);

    buttonDarkTex = LoadTexture("resources/uiTextures/button_dark.png");
    SetTextureFilter(buttonDarkTex, TEXTURE_FILTER_POINT);

    buttonDarkHoverTex = LoadTexture("resources/uiTextures/button_dark_hover.png");
    SetTextureFilter(buttonDarkHoverTex, TEXTURE_FILTER_POINT);
}

void UnloadUITextures(void) {
    UnloadTexture(levelButtonFrameTex);
    UnloadTexture(levelButtonFrameHoverTex);
    UnloadTexture(backgroundStartTex);
    UnloadTexture(backgroundGreenTreesTex);
    UnloadTexture(backgroundColorfulTreesTex);
    UnloadTexture(backgroundDarkTreesTex);
    UnloadTexture(logoTex);
    UnloadTexture(levelsPanelTex);
    UnloadTexture(victoryPanelTex);
    UnloadTexture(defeatPanelTex);
    UnloadTexture(gameplayPanelTex);
    UnloadTexture(pausePanelTex);
    UnloadTexture(playerPortraitTex);
    UnloadTexture(playerPortraitBlindTex);
    UnloadTexture(playerPortraitInvisibleTex);
    UnloadTexture(playerPortraitBlindInvisibleTex);
    UnloadTexture(energyIconTex);
    UnloadTexture(crystalIconTex);
    UnloadTexture(roundIconTex);
    UnloadTexture(statsPanelTex);
    UnloadTexture(statsPanelVictoryTex);
    UnloadTexture(statsPanelDefeatTex);
    UnloadTexture(buttonLightTex);
    UnloadTexture(buttonLightHoverTex);
    UnloadTexture(buttonDarkTex);
    UnloadTexture(buttonDarkHoverTex);
}

float CalculateFontSizeByHeight(Font font, const char *text, float targetHeight) {
    float baseSize = 100.0f;
    float spacing = 1.0f;
    
    Vector2 textSize = MeasureTextEx(font, text, baseSize, spacing);
    
    if (textSize.y == 0) return targetHeight;
    
    float finalFontSize = (targetHeight / textSize.y) * baseSize;
    
    return finalFontSize;
}

float CalculateFontSizeByWidth(Font font, const char *text, float maxWidth) {
    if (text == NULL || maxWidth <= 0.0f) return 0.0f;

    float baseSize = 100.0f;
    float spacing = baseSize / 15.0f;

    Vector2 textSize = MeasureTextEx(font, text, baseSize, spacing);

    if (textSize.x <= 0.0f) return 0.0f;

    float finalFontSize = (maxWidth / textSize.x) * baseSize;

    return finalFontSize;
}

void DrawBackground(int n) {
    Texture2D backgroundTex;
    switch (n) {
        case 0:
            backgroundTex = backgroundStartTex;
            break;
        case 1:
            backgroundTex = backgroundGreenTreesTex;
            break;
        case 2:
            backgroundTex = backgroundColorfulTreesTex;
            break;
        case 3:
            backgroundTex = backgroundDarkTreesTex;
            break;
        default:
            backgroundTex = backgroundStartTex;
            break;
    }
    Rectangle source = { 0, 0, (float)backgroundTex.width, (float)backgroundTex.height }; //altura do png e largura
    Rectangle dest   = { 0.0f, 0.0f, (float)windowWidth, (float)windowHeight };
    DrawTexturePro(backgroundTex, source, dest, (Vector2){ 0, 0 }, 0.0f, WHITE); //adapta a pixelart para quaisquer alteracoes na resolucao da tela
}

void DrawBackgroundDarkFilter() {
    DrawRectangle(0, 0, windowWidth, windowHeight, (Color) {0, 0, 0, 100});
}

void DrawLevelsPanel(int x, int y, int width) {
    Rectangle source = { 0, 0, (float)levelsPanelTex.width, (float)levelsPanelTex.height }; //altura do png e largura
    Rectangle dest   = { (float) x, (float) y, (float) width, (float)((float)levelsPanelTex.height/(float)levelsPanelTex.width) * width };
    DrawTexturePro(levelsPanelTex, source, dest, (Vector2){ 0, 0 }, 0.0f, WHITE); //adapta a pixelart para quaisquer alteracoes na resolucao da tela
}

void DrawGameplayPanel(int x, int y, int width) {
    Rectangle source = { 0, 0, (float)gameplayPanelTex.width, (float)gameplayPanelTex.height }; //altura do png e largura
    Rectangle dest   = { (float) x, (float) y, (float) width, (float)((float)gameplayPanelTex.height/(float)gameplayPanelTex.width) * width };
    DrawTexturePro(gameplayPanelTex, source, dest, (Vector2){ 0, 0 }, 0.0f, WHITE); //adapta a pixelart para quaisquer alteracoes na resolucao da tela
}

void DrawLogo() {
    Rectangle logoRecBasedWidth = { windowWidth/4, windowHeight/6, (float)windowWidth/2, (float)((float)logoTex.height / (float)logoTex.width)*((float)windowWidth/2.0f) };
	Rectangle logoRecBasedHeight = { windowWidth/2 - ((float)((float)logoTex.width/(float)logoTex.height) * (windowHeight/5))/2, windowHeight/6, (float)((float)logoTex.width/(float)logoTex.height) * (windowHeight/5), windowHeight/5};
	Rectangle logoRec;
	if (logoRecBasedWidth.width < logoRecBasedHeight.width) {
		logoRec = logoRecBasedWidth;
	} else {
		logoRec = logoRecBasedHeight;
	}

    Rectangle source = { 0, 0, (float)logoTex.width, (float)logoTex.height }; //altura do png e largura
    Rectangle dest   = logoRec;
    DrawTexturePro(logoTex, source, dest, (Vector2){ 0, 0 }, 0.0f, WHITE); //adapta a pixelart para quaisquer alteracoes na resolucao da tela
}

Button* createButton(Rectangle rec, void (*func) (void), char* str) {
    Button* newButton = (Button*) malloc(sizeof(Button));
    Rectangle* newRectangle = (Rectangle*) malloc(sizeof(Rectangle));
    newRectangle->x = rec.x;
    newRectangle->y = rec.y;
    newRectangle->width = rec.width;
    newRectangle->height = rec.height;


    newButton->rec = newRectangle;
    newButton->func = func;
    strcpy(newButton->str, str);
    newButton->hover = false;

    return newButton;
}

void createButtons() {
    // START
    Button* startButton = createButton((Rectangle) {windowWidth/2 - buttonLightTex.width/2, windowHeight - windowHeight/3, buttonLightTex.width, buttonLightTex.height}, goToMenu, "JOGAR");
	startScreenButtons[countStartScreenButtons] = startButton;
	countStartScreenButtons++;

    // GAMEPLAY END

    Button* playAgainEndGameplayButton = createButton((Rectangle) {windowWidth/2 - buttonLightTex.width/2 - defaultButtonGap - buttonLightTex.width, windowHeight - windowHeight/3, buttonLightTex.width, buttonLightTex.height}, playSameLevel, "DE NOVO");
	endGameplayScreenButtons[countEndGameplayScreenButtons] = playAgainEndGameplayButton;
	countEndGameplayScreenButtons++;

    Button* backToMenuEndGameplayButton = createButton((Rectangle) {windowWidth/2 - buttonLightTex.width/2, windowHeight - windowHeight/3, buttonLightTex.width, buttonLightTex.height}, backToMenu, "MENU");
	endGameplayScreenButtons[countEndGameplayScreenButtons] = backToMenuEndGameplayButton;
	countEndGameplayScreenButtons++;

    Button* playNextLevelEndGameplayButton = createButton((Rectangle) {windowWidth/2 + buttonLightTex.width/2 + defaultButtonGap, windowHeight - windowHeight/3, buttonLightTex.width, buttonLightTex.height}, playNextLevel, "PROXIMA");
	endGameplayScreenButtons[countEndGameplayScreenButtons] = playNextLevelEndGameplayButton;
	countEndGameplayScreenButtons++;

    // GAMEPLAY PAUSE

    Button* resumePauseGameplayButton = createButton((Rectangle) {defaultCenterButtonX, defaultCenterButtonY - defaultButtonGap - defaultButtonSize.y, defaultButtonSize.x, defaultButtonSize.y}, backToGameplay, "CONTINUAR");
	pauseGameplayScreenButtons[countPauseGameplayScreenButtons] = resumePauseGameplayButton;
	countPauseGameplayScreenButtons++;

    Button* giveUpPauseGameplayButton = createButton((Rectangle) {defaultCenterButtonX, defaultCenterButtonY, defaultButtonSize.x, defaultButtonSize.y}, giveUp, "DESISTIR");
	pauseGameplayScreenButtons[countPauseGameplayScreenButtons] = giveUpPauseGameplayButton;
	countPauseGameplayScreenButtons++;

    Button* menuLevelPauseGameplayButton = createButton((Rectangle) {defaultCenterButtonX, defaultCenterButtonY + defaultButtonGap + defaultButtonSize.y, defaultButtonSize.x, defaultButtonSize.y}, backToMenu, "MENU");
	pauseGameplayScreenButtons[countPauseGameplayScreenButtons] = menuLevelPauseGameplayButton;
	countPauseGameplayScreenButtons++;
}

void DrawButtonFrame(Rectangle* rec, Texture2D* buttonTexture, Texture2D* buttonHoverTexture, bool hover) {
    Texture2D frameTex;
    if(hover) {
        frameTex = *buttonHoverTexture;
    } else {
        frameTex = *buttonTexture;
    }
    Rectangle source = { 0, 0, (float)frameTex.width, (float)frameTex.height }; //altura do png e largura
    Rectangle dest   = { (float)rec->x, (float)rec->y, (float)rec->width, (float)rec->height }; //preencher o tile
    DrawTexturePro(frameTex, source, dest, (Vector2){ 0, 0 }, 0.0f, WHITE); //adapta a pixelart para quaisquer alteracoes na resolucao da tela
}

void DrawButtonText(Button* button) {
    float fontSize = CalculateFontSizeByHeight(fontDefault, button->str, button->rec->height * 0.45f);
    Vector2 textSize = MeasureTextEx(fontDefault, button->str, fontSize, 2);

    Vector2 textPositionPixel;
    textPositionPixel.x = button->rec->x + (button->rec->width / 2.0f) - (textSize.x / 2.0f);
    textPositionPixel.y = button->rec->y + (button->rec->height / 2.0f) - (textSize.y / 2.0f);

    DrawTextEx(fontDefault, button->str, (Vector2) {textPositionPixel.x + 2, textPositionPixel.y + 2}, fontSize, 2, TEXT_SHADOW_COLOR);
    if(button->hover) {
        DrawTextEx(fontDefault, button->str, (Vector2) {textPositionPixel.x, textPositionPixel.y}, fontSize, 2, TEXT_COLOR_HOVER);
    } else {
        DrawTextEx(fontDefault, button->str, (Vector2) {textPositionPixel.x, textPositionPixel.y}, fontSize, 2, TEXT_COLOR);
    }
}

void updateButton(Button* button, Rectangle rec) {
    button->rec->x = rec.x;
    button->rec->y = rec.y;
    button->rec->width = rec.width;
    button->rec->height = rec.height;
}

void DrawButton(Button* button, Texture2D* buttonTexture, Texture2D* buttonHoverTexture) {
    //button->rec->x = windowWidth/2 - buttonLightTex.width/2;
    //button->rec->y = windowHeight - windowHeight/3;
    if(button->rec->width > 0 && button->rec->height > 0) {
        DrawButtonFrame(button->rec, buttonTexture, buttonHoverTexture, button->hover);
        DrawButtonText(button);
    }
}



void goToMenu() {
    currentScreen = SCREEN_MENU;
    currentScreenGameplay = SCREEN_GAMEPLAY_GAMEPLAY;
}

void goToGameplayScreen() {
    currentScreen = SCREEN_GAMEPLAY;
    currentScreenGameplay = SCREEN_GAMEPLAY_GAMEPLAY;
}

void verifyMouseButtons(Button* buttons[10], int countButtons) {
    if(countButtons < 0) {
        return;
    }
    if(countButtons > 10) {
        countButtons = 10;
    }
    Vector2 mousePos = GetMousePosition();
    for(int i = 0; i < countButtons; i++) {
        if(CheckCollisionPointRec(mousePos, *(buttons[i]->rec))) {
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                buttons[i]->func();
                PlaySound(selectSound);
            }
            buttons[i]->hover = true;
        } else {
            buttons[i]->hover = false;
        }
    }
}


void backToMenu() {
    freeLevel(currentLevel);
    goToMenu();
}

void giveUp() {
    strcpy(currentLevel->endReason, "Voce desistiu");
    finishGame();
}

void playNextLevel() {
    int levelN = currentLevel->numLevel;
    freeLevel(currentLevel);
    if(levelN + 1 > countLevels) {
        goToMenu();
    } else {
        gameplayScreenToDraw = playLevel(levels[levelN]);
        goToGameplayScreen();
    }
}

void playSameLevel() {
    int levelN = currentLevel->numLevel;
    freeLevel(currentLevel);
    gameplayScreenToDraw = playLevel(levels[levelN-1]);
    goToGameplayScreen();
}