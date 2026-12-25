#include "../types/duel_field.h"

/* Closes the popup through its shared reference when the object's byte at +4 is clear. */
GAME_FN(0x44dcd0, THISCALL, uint32_t, DuelField_CloseDonePopup, (DuelField *self)) {
    uint32_t popup = FIELD(uint32_t, self, 0x1308);
    if (popup != 0 && FIELD(uint8_t, popup, 4) == 0) {
        uint32_t vtbl = FIELD(uint32_t, self, 0x1304);
        return CALL_THIS(FIELD(uint32_t, vtbl, 4), (uint8_t *)self + 0x1304);
    }
    return popup;
}
