#include "../decomp.h"

GAME_FN(0x565080, THISCALL, void, Thread_CreateEvent, (void *self)) {
    CALL_THIS(((uint32_t *)FIELD(uint32_t *, self, 0))[0x28 / 4], self);
    FIELD(uint32_t, self, 0xc) = WIN32(CreateEventA, 0, 0, 0, 0);
    FIELD(uint8_t, self, 4) = 1;
    FIELD(uint8_t, self, 5) = 1;
}
