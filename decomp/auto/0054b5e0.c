#include "../decomp.h"

/* sets the byte flag at +0x11; when it changes, notifies a global object with the inverted value */
GAME_FN(0x54b5e0, THISCALL, void, SoftCursor_SetHidden, (uint8_t *self, uint32_t value)) {
    uint8_t v = (uint8_t)value;
    if (self[0x11] != v) {
        self[0x11] = v;
        uint32_t r = CALL_STD(AT_ThreadTable_GetApp, (uint32_t)(v == 0));
        CALL(Window_HideCursor, r + 0x14, (uint32_t)(v == 0));
    }
}
