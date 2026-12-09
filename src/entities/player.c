#include <raylib.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>

#include "../../include/player.h"
#include "../../include/config.h"
#include "../../include/map.h"
#include "../../include/level.h"
#include "../../include/gameplay_screen.h"
#include "../../include/mapElements.h"
#include "../../include/effects.h"
#include "../../include/sound.h"

Texture2D playerDownTex;
Texture2D playerUpTex;
Texture2D playerLeftTex;
Texture2D playerRightTex;
Texture2D playerArmorDownTex;
Texture2D playerArmorUpTex;
Texture2D playerArmorLeftTex;
Texture2D playerArmorRightTex;



void LoadPlayerTextures(void){
    playerDownTex = LoadTexture("resources/player_pokemon/player_down.png");
    SetTextureFilter(playerDownTex, TEXTURE_FILTER_POINT);

    playerUpTex = LoadTexture("resources/player_pokemon/player_up.png");
    SetTextureFilter(playerUpTex, TEXTURE_FILTER_POINT);

    playerLeftTex = LoadTexture("resources/player_pokemon/player_left.png");
    SetTextureFilter(playerLeftTex, TEXTURE_FILTER_POINT);

    playerRightTex = LoadTexture("resources/player_pokemon/player_right.png");
    SetTextureFilter(playerRightTex, TEXTURE_FILTER_POINT);

    playerArmorDownTex = LoadTexture("resources/player_pokemon/player_armor_down.png");
    SetTextureFilter(playerArmorDownTex, TEXTURE_FILTER_POINT);

    playerArmorUpTex = LoadTexture("resources/player_pokemon/player_armor_up.png");
    SetTextureFilter(playerArmorUpTex, TEXTURE_FILTER_POINT);

    playerArmorLeftTex = LoadTexture("resources/player_pokemon/player_armor_left.png");
    SetTextureFilter(playerArmorLeftTex, TEXTURE_FILTER_POINT);

    playerArmorRightTex = LoadTexture("resources/player_pokemon/player_armor_right.png");
    SetTextureFilter(playerArmorRightTex, TEXTURE_FILTER_POINT);


}

void UnloadPlayerTextures(void){
    UnloadTexture(playerDownTex);
    UnloadTexture(playerUpTex);
    UnloadTexture(playerLeftTex);
    UnloadTexture(playerRightTex);
    UnloadTexture(playerArmorDownTex);
    UnloadTexture(playerArmorUpTex);
    UnloadTexture(playerArmorLeftTex);
    UnloadTexture(playerArmorRightTex);

}



Player* createPlayer(int x, int y, int energy, float radius, ControlKeys* controlKeys) {
    Player* player = (Player*) malloc(sizeof(Player));
    Vector2* positionPixel = (Vector2*) malloc(sizeof(Vector2));
    player->x = x;
    player->y = y;
    player->energy = energy;
    player->crystals = 0;
    player->radius = radius;
    player->controlKeys = controlKeys;
    /*player->sprites[DIR_DOWN]= LoadTexture("resources/player_pokemon/player_down.png");
    player->sprites[DIR_UP]= LoadTexture("resources/player_pokemon/player_up.png");
    player->sprites[DIR_RIGHT]= LoadTexture("resources/player_pokemon/player_right.png");
    player->sprites[DIR_LEFT]= LoadTexture("resources/player_pokemon/player_left.png");
    */
    player->direction = 'd';

    positionPixel->x = startMapX + (x * tile) + (tile / 2);
    positionPixel->y = startMapY + (y * tile) + (tile / 2);
    
    player->positionPixel = positionPixel;
    
    for(int i = 0; i < MAX_EFFECTS; i++) {
        strcpy(player->badEffects[i], "");
    }
    player->nBadEffects = 0;

    for(int i = 0; i < MAX_EFFECTS; i++) {
        strcpy(player->goodEffects[i], "");
    }
    player->nGoodEffects = 0;

    return player;
}

ControlKeys* createControlKeys(int keyUp, int keyLeft, int keyDown, int keyRight) {
    ControlKeys* controlKeys = (ControlKeys*) malloc(sizeof(ControlKeys));
    controlKeys->keyUp = keyUp;
    controlKeys->keyLeft = keyLeft;
    controlKeys->keyDown = keyDown;
    controlKeys->keyRight = keyRight;

    return controlKeys;
}



void DrawPlayer(Player* player) {
    Texture2D tex;
    if (hasPlayerEffect(player, "shield")){
        switch(player->direction){
            case 'd':
                tex = playerArmorDownTex;
                break;
            case 'u':
                tex = playerArmorUpTex;
                break;
            case 'l':
                tex = playerArmorLeftTex;
                break;
            case 'r':
                tex = playerArmorRightTex;
                break;
        }
    }else{
        switch(player->direction){
            case 'd':
                tex = playerDownTex;
                break;
            case 'u':
                tex = playerUpTex;
                break;
            case 'l':
                tex = playerLeftTex;
                break;
            case 'r':
                tex = playerRightTex;
                break;
        }
    }
    Rectangle source = { 0, 0, (float)tex.width, (float)tex.height };
    Rectangle dest = {
        player->positionPixel->x - tile / 2.0f,
        player->positionPixel->y - tile / 2.0f,
        (float)tile, (float)tile
    };
    DrawTexturePro(tex, source, dest, (Vector2){ 0, 0 }, 0.0f, WHITE);
}





int isWalkable(Map* map, int x, int y) {
    if(x < 0 || x >= map->width || y < 0 || y >= map->height) {
        return 0;
    }
    if(map->grid[y*map->width + x] == '#') {
        return 0;
    }
    return 1;
}

void movePlayer(char axis, int step, Level* level, Player* player) {
    int x = player->x;
    int y = player->y;

    bool move = false;

    if(player->energy > 0) {
        if(axis == 'x') {
            if(isWalkable(level->map, x + step, y)) {
                player->x += step;
                strcpy(level->currentMessage, "");
                move = true;
            } else {
                strcpy(level->currentMessage, "Obstaculo no Caminho");
                return;
            }
        } else if(axis == 'y') {
            if(isWalkable(level->map, x, y + step)) {
                player->y += step;
                strcpy(level->currentMessage, "");
                move = true;
            } else {
                strcpy(level->currentMessage, "Obstaculo no Caminho");
                return;
            }
        }
        player->energy--;
    }
    if(move) {
        level->round++;
    }

    if(player->energy <= 0) {
        strcpy(level->endReason, "Sua energia chegou a 0");
        finishGame();
    }
    
}



char verifyPlayerTile(Player* player, Map* map) {
    return map->grid[player->y*map->width + player->x];
}

void getCrystal(Player* player, Map* map) {
    player->crystals ++;
    map->grid[player->y*map->width + player->x] = 'e';
}

void hitTrap(Player* player, Level* level) {
    if (hasPlayerEffect(player, "shield")){
        strcpy(level->currentMessage, TextFormat("A Armadilha nao deu dano!"));
    }
    else{
        player->energy -= trapDamage;
        if(player->energy < 0) {
            player->energy = 0;        
        }
        strcpy(level->currentMessage, TextFormat("-%d de energia e efeitos positivos limpos", trapDamage));
    }
    level->map->grid[player->y*level->map->width + player->x] = 'e';
    clearGoodEffects(player);               
}

void clearBadEffects(Player* player) {
    for(int i = 0; i < player->nBadEffects; i++) {
        strcpy(player->badEffects[i], "");
    }
    player->nBadEffects = 0;
}

void clearGoodEffects(Player* player) {
    for(int i = 0; i < player->nGoodEffects; i++) {
        strcpy(player->goodEffects[i], "");
    }
    player->nGoodEffects = 0;
}

void getRecover(Player* player, Level* level) {
    player->energy += recoverEnergy;
    if(player->energy > level->maxEnergy) {
        if(recoverHealsMoreThanMax) {
            level->maxEnergy = player->energy;
        } else {
            player->energy = level->maxEnergy;
        }
    }
    level->map->grid[player->y*level->map->width + player->x] = 'e';

    clearBadEffects(player);
    strcpy(level->currentMessage, TextFormat("+%d de energia e efeitos negativos limpos", recoverEnergy));
}

void updatePlayer(Player* player) {
    player->positionPixel->x = startMapX + (player->x * tile) + (tile / 2);
    player->positionPixel->y = startMapY + (player->y * tile) + (tile / 2);
}

int generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

void getRandomEvent(Player* player, Map* map) {
    switch (generateRandomNumber(0, 2)) {
        case 0:
            applyPlayerBadEffect(player, "blindness");
            break;
        case 1:
            applyPlayerBadEffect(player, "invisibility");
            break;
        case 2:
            applyPlayerGoodEffect(player, "shield");
            break;
    }
    map->grid[player->y*map->width + player->x] = 'e';
}

bool playerWinLevel(Player* player, Level* level) {
    return player->crystals >= level->minCrystals && level->map->grid[player->y * level->map->width + player->x] == 'f'; 
}

