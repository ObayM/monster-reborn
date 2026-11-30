#include "../decomp.h"

/* creates an unnamed auto-reset event after a virtual call, and sets two flag bytes */
GAME_FN(0x565080, THISCALL, void, Event_Init_565080, (void *self)) {
    CALL_THIS(((uint32_t *)FIELD(uint32_t *, self, 0))[0x28 / 4], self);
    FIELD(uint32_t, self, 0xc) = CALL_STD(GAME_VAR(uint32_t, 0x5da1b4), 0, 0, 0, 0);
    FIELD(uint8_t, self, 4) = 1;
    FIELD(uint8_t, self, 5) = 1;
}
