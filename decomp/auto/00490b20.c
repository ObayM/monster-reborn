#include "../decomp.h"

/* waits for the worker: clears a flag, creates an event, calls vtable slot 1 on the base object, waits on the event, then closes it */
GAME_FN(0x490b20, THISCALL, uint32_t, Music_Play, (uint8_t *self)) {
    uint8_t *base;
    if (FIELD(uint8_t, self, -0x56) == 0) {
        return 0;
    }
    base = self - 0x6c;
    CALL(Music_OpenReader, base);
    FIELD(uint8_t, self, -0x55) = 0;
    FIELD(uint32_t, self, -0x50) = WIN32(CreateEventA, 0, 0, 0, 0);
    CALL_THIS(((uint32_t *)FIELD(uint32_t, base, 0))[1], base);
    WIN32(WaitForSingleObject, FIELD(uint32_t, self, -0x50), 0xffffffff);
    WIN32(CloseHandle, FIELD(uint32_t, self, -0x50));
    FIELD(uint32_t, self, -0x50) = 0;
    return 1;
}
