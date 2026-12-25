#include "../decomp.h"

/* resets state at Dialog_NextText with high byte of self and clears following dwords */
GAME_FN(0x5bf510, THISCALL, void, Dialog_ConstructText, (void *self)) {
    Dialog_NextText = (uint8_t)((uintptr_t)self >> 24);
    Dialog_NextTextStart = 0;
    Dialog_NextTextLength = 0;
    Dialog_NextTextRoom = 0;
}
