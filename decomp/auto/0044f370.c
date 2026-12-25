#include "../types/screen_effect.h"

/* Adds 12 to the timer; the effect stays busy while it is at most 0x100. */
GAME_FN(0x44f370, THISCALL, uint32_t, SetEffect_Update, (SetEffect *setEffect)) {
    uint32_t time = setEffect->effect.time + 0x0c;
    uint8_t busy = (int32_t)time <= 0x100;

    setEffect->effect.time = time;
    setEffect->effect.busy = busy;

    return (time & 0xffffff00u) | busy;
}
