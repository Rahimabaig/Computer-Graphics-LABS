#ifndef SOUND_H
#define SOUND_H

#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

// Play sound once
inline void playSound(const char* filename) {
    PlaySound(filename, NULL, SND_FILENAME | SND_ASYNC);
}

// Play sound in loop (background music)
inline void playSoundLoop(const char* filename) {
    PlaySound(filename, NULL, SND_FILENAME | SND_LOOP | SND_ASYNC);
}

// Stop sound
inline void stopSound() {
    PlaySound(NULL, 0, 0);
}

#endif
