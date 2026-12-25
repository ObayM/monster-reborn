#include "../types/screen.h"

/* reads the screen's unknown_08 flag */
GAME_FN(0x44c700, THISCALL, uint8_t, Screen_GetFlag, (Screen *screen)) {
    return screen->unknown_08;
}
