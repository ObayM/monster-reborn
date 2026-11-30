#include "../decomp.h"

/* waits for the worker: clears a flag, creates an event, calls vtable slot 1 on the base object, waits on the event, then closes it */
GAME_FN(0x490b20, THISCALL, uint32_t, sub_490b20_490b20, (uint8_t *self)) {
    uint8_t *base;
    if (FIELD(uint8_t, self, -0x56) == 0) {
        return 0;
    }
    base = self - 0x6c;
    CALL_THIS(0x48ffe0, base);
    FIELD(uint8_t, self, -0x55) = 0;
    FIELD(uint32_t, self, -0x50) = CALL_STD(GAME_VAR(uint32_t, 0x5da1b4), 0, 0, 0, 0);
    CALL_THIS(((uint32_t *)FIELD(uint32_t, base, 0))[1], base);
    CALL_STD(GAME_VAR(uint32_t, 0x5da1bc), FIELD(uint32_t, self, -0x50), 0xffffffff);
    CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), FIELD(uint32_t, self, -0x50));
    FIELD(uint32_t, self, -0x50) = 0;
    return 1;
}
