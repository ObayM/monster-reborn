#include "../decomp.h"

/* returns the byte global at Window_Fullscreen (only AL is written; upper EAX bits are untouched) */
GAME_FN(0x494030, CDECLCALL, uint8_t, Window_GetFullscreen, (void)) {
    return Window_Fullscreen;
}
