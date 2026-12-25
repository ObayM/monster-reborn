#include "../decomp.h"

/* Closes with an answer for the duel. */
GAME_FN(0x43e0a0, THISCALL, uint32_t, Popup_Close, (void *self, uint32_t value)) {
    FIELD(uint32_t, self, 0x14) = 0xffffffff;
    FIELD(uint32_t, self, 0x10) = value;
    CALL(Dialog_SetAnswer, value);
    return CALL_THIS(FIELD(uint32_t, FIELD(void *, self, 0), 0x28), self);
}
