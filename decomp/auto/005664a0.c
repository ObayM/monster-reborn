#include "../decomp.h"

/* returns 1 if any entry in list `idx` has a vtable[3] check that returns nonzero; skipped when flag at 0x5c8 is set */
GAME_FN(0x5664a0, THISCALL, uint32_t, sub_5664a0_5664a0, (uint8_t *self, int32_t idx)) {
    if (FIELD(uint8_t, self, 0x5c8) == 0) {
        uint32_t *endp = (uint32_t *)(self + (idx + 5) * 0x10);
        uint32_t it = FIELD(uint32_t, self, idx * 0x10 + 0x4c);
        while (it != *endp) {
            uint32_t *pair = (uint32_t *)FIELD(uint32_t, (void *)it, 4);
            uint32_t obj = pair[0];
            uint32_t arg = pair[1];
            uint32_t fn = ((uint32_t *)*(uint32_t *)obj)[3];
            uint32_t r = CALL_THIS(fn, obj, arg);
            if ((r & 0xff) != 0) {
                return 1;
            }
            it += 8;
        }
    }
    return 0;
}
