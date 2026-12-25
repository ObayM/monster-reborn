#include "../decomp.h"

/* ensures the object at +0x214 exists (creating it via Pad_CreateDevice if needed), then calls its vtable[0]; returns -1 on creation failure */
GAME_FN(0x547950, THISCALL, uint32_t, Pad_Poll, (uint8_t *self)) {
    if (FIELD(uint32_t, self, 0x214) == 0) {
        if (CALL(Pad_CreateDevice, self) != 0) {
            return 0xffffffff;
        }
    }
    uint32_t obj = FIELD(uint32_t, self, 0x214);
    uint32_t vtbl = FIELD(uint32_t, obj, 0);
    return CALL_THIS(FIELD(uint32_t, vtbl, 0), obj);
}
