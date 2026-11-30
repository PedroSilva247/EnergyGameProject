#ifndef SOUND_H
#define SOUND_H

#include <raylib.h>

extern Sound crystalSound;
extern Sound defeatSound;
extern Sound selectSound;
extern Sound finishLineSound;
extern Sound recoverSound;
extern Sound victorySound;
extern Sound trapSound;
extern Sound randomEventSound;


extern Music menuMusic;
extern Music gameMusic;


void LoadSounds(void);
void UnloadSounds(void);
void UpdateMusic(void);
void setVolumes(void);


#endif

