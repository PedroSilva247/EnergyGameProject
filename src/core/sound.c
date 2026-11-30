#include "../../include/sound.h"
#include "../../include/config.h"
#include "../../include/level.h"


Sound crystalSound;
Sound defeatSound;
Sound selectSound;
Sound finishLineSound;
Sound recoverSound;
Sound victorySound;
Sound trapSound;
Sound randomEventSound;


Music gameMusic;
Music menuMusic;



void LoadSounds(void){
    crystalSound = LoadSound("resources/sounds/getCrystal.wav");
    defeatSound = LoadSound("resources/sounds/Defeat.wav");
    selectSound = LoadSound("resources/sounds/Select.wav");
    finishLineSound = LoadSound("resources/sounds/gateOpen.wav");
    recoverSound = LoadSound("resources/sounds/recover.wav");
    victorySound = LoadSound("resources/sounds/Victory.wav");
    trapSound = LoadSound("resources/sounds/trap.wav");
    randomEventSound = LoadSound("resources/sounds/random_event.wav");


    menuMusic = LoadMusicStream("resources/sounds/menu.mp3");
    gameMusic = LoadMusicStream("resources/sounds/game.mp3");
}

void UnloadSounds(void){
    UnloadSound(crystalSound);
    UnloadSound(defeatSound);
    UnloadSound(selectSound);
    UnloadSound(finishLineSound);
    UnloadSound(recoverSound);
    UnloadSound(victorySound);
    UnloadSound(randomEventSound);
    UnloadSound(trapSound);

    UnloadMusicStream(menuMusic);
    UnloadMusicStream(gameMusic);
}

void setVolumes() {
    SetMusicVolume(menuMusic, 0.5f);
    SetMusicVolume(gameMusic, 0.5f);

    SetSoundVolume(crystalSound, 0.6f);
    SetSoundVolume(defeatSound, 0.6f);
    SetSoundVolume(selectSound, 0.6f);
    SetSoundVolume(finishLineSound, 0.6f);
    SetSoundVolume(recoverSound, 0.4f);
    SetSoundVolume(trapSound, 0.6f);
    SetSoundVolume(randomEventSound, 0.6f);
    SetSoundVolume(victorySound, 0.6f);
}

void UpdateMusic(void){
    if (currentScreen == SCREEN_GAMEPLAY){
        if (IsMusicStreamPlaying(menuMusic)) {
            StopMusicStream(menuMusic);
        }
        if (!IsMusicStreamPlaying(gameMusic) && currentScreenGameplay!=SCREEN_GAMEPLAY_END) {
            PlayMusicStream(gameMusic);
        }
        UpdateMusicStream(gameMusic);
    } else{
        if (IsMusicStreamPlaying(gameMusic)) {
            StopMusicStream(gameMusic);
        }
        if (!IsMusicStreamPlaying(menuMusic)) {
            PlayMusicStream(menuMusic);
        }
        UpdateMusicStream(menuMusic);
    }
}



