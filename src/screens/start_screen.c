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




void verifyKeyboardStart() {
    if (IsKeyPressed(KEY_ESCAPE)){
        quit = true;
    }  
}

void DrawStartScreen() {
    DrawBackground(0);
    DrawLogo();
    Rectangle buttonBasedWidthRec = {windowWidth/2 - (windowWidth * 0.2f)/2, (windowHeight * 0.8) - (((float) buttonLightTex.height / (float) buttonLightTex.width) * (windowWidth * 0.2f)) / 2, windowWidth * 0.2f, ((float) buttonLightTex.height / (float) buttonLightTex.width) * (windowWidth * 0.2f)};
    Rectangle buttonBasedHeightRec = {windowWidth/2 - (((float) buttonLightTex.width / (float) buttonLightTex.height) * (windowHeight*0.075f))/2, (windowHeight * 0.8) - windowHeight*0.075f, ((float) buttonLightTex.width / (float) buttonLightTex.height) * (windowHeight*0.075f), windowHeight*0.075f};

    Rectangle buttonRec;
    if(buttonBasedHeightRec.width < buttonBasedWidthRec.width) {
        buttonRec = buttonBasedHeightRec;
    } else {
        buttonRec = buttonBasedWidthRec;
    }
    updateButton(startScreenButtons[0], buttonRec);
    DrawButton(startScreenButtons[0], &buttonLightTex, &buttonLightHoverTex);
    verifyMouseButtons(startScreenButtons, countStartScreenButtons);
    verifyKeyboardStart();
}

