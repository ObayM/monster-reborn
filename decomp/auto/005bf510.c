#include "../decomp.h"

/* starts the dialog's text over, remembering the top byte of the dialog pointer */
GAME_FN(0x5bf510, THISCALL, void, Dialog_ConstructText, (void *self)) {
    Dialog_NextText = (uint8_t)((uintptr_t)self >> 24);
    Dialog_NextTextStart = 0;
    Dialog_NextTextLength = 0;
    Dialog_NextTextRoom = 0;
}
