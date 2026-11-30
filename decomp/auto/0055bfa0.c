#include "../decomp.h"

/* resets a holder: frees the old object if one was held, then allocates and constructs a new one */
GAME_FN(0x55bfa0, THISCALL, void, sub_55bfa0_55bfa0, (uint8_t *self)) {
    uint8_t had = self[0];
    uint32_t obj;
    self[0] = 0;
    if (had != 0) {
        uint32_t old = FIELD(uint32_t, self, 4);
        FIELD(uint32_t, self, 4) = 0;
        CALL_CDECL(0x54a2d0, old);
    } else {
        FIELD(uint32_t, self, 4) = 0;
    }
    obj = CALL_CDECL(0x54a1d0, 1);
    if (obj != 0) {
        obj = CALL_THIS(0x55dcf0, obj);
    }
    FIELD(uint32_t, self, 4) = obj;
    self[0] = 1;
}
