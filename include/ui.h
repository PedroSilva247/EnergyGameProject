#ifndef UI
#define UI

#include <raylib.h>

extern Texture2D levelButtonFrameTex;
extern Texture2D levelButtonFrameHoverTex;
extern Texture2D backgroundStartTex;
extern Texture2D backgroundGreenTreesTex;
extern Texture2D backgroundColorfulTreesTex;
extern Texture2D backgroundDarkTreesTex;
extern Texture2D logoTex;
extern Texture2D buttonLightTex;
extern Texture2D buttonLightHoverTex;
extern Texture2D levelsPanelTex;
extern Texture2D victoryPanelTex;
extern Texture2D defeatPanelTex;
extern Texture2D gameplayPanelTex;
extern Texture2D mapFrameTex;
extern Texture2D pausePanelTex;
extern Texture2D playerPortraitTex;
extern Texture2D playerPortraitBlindTex;
extern Texture2D playerPortraitInvisibleTex;
extern Texture2D playerPortraitBlindInvisibleTex;
extern Texture2D iconBlindnessTex;
extern Texture2D iconInvisibilityTex;
extern Texture2D statsPanelTex;
extern Texture2D energyIconTex;
extern Texture2D crystalIconTex;
extern Texture2D statsPanelVictoryTex;
extern Texture2D statsPanelDefeatTex;
extern Texture2D roundIconTex;
extern Texture2D buttonDarkTex;
extern Texture2D buttonDarkHoverTex;
extern Texture2D statsPanel;



typedef struct struct_button {
    Rectangle* rec;
    void (*func) (void);
    char str[30];
    bool hover;
} Button;

extern Vector2 defaultButtonSize;
extern float defaultCenterButtonX;
extern float defaultCenterButtonY;
extern float defaultButtonGap;

extern float buttonEndGameplayScreenY;

extern Button* startScreenButtons[10];
extern int countStartScreenButtons;

extern Button* endGameplayScreenButtons[10];
extern int countEndGameplayScreenButtons;

extern Button* pauseGameplayScreenButtons[10];
extern int countPauseGameplayScreenButtons;

static inline float max_float(float a, float b) {
    return a > b ? a : b;
}

static inline float min_float(float a, float b) {
    return a < b ? a : b;
}

static inline float clamp(float min, float def, float max) {
    return max_float(min, min_float(max, def*(float)((float)windowWidth/1500.0f)));
};

float clamp(float min, float def, float max);

void LoadUITexturePack();

void UnloadUITextures(void);

float CalculateFontSizeByHeight(Font font, const char *text, float targetHeight);

float CalculateFontSizeByWidth(Font font, const char *text, float maxWidth);

void DrawBackground(int n);

void DrawBackgroundDarkFilter();



void DrawLevelsPanel(int x, int y, int width);

void DrawGameplayPanel(int x, int y, int width);

void DrawLogo();

Button* createButton(Rectangle rec, void (*func) (void), char* str);

void createButtons();

void DrawButtonFrame(Rectangle* rec,Texture2D* buttonTexture, Texture2D* buttonHoverTexture, bool hover);

void DrawButtonText(Button* button);

void DrawButton(Button* button, Texture2D* buttonTexture, Texture2D* buttonHoverTexture);

void updateButton(Button* button, Rectangle rec);

void goToMenu();

void backToMenu();

void giveUp();

void playNextLevel();

void playSameLevel();

void verifyMouseButtons(Button* buttons[10], int countButtons);


#endif