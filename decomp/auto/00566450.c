#include "../decomp.h"

/* one of the keys set for this action is down */
GAME_FN(0x566450, THISCALL, uint8_t, Keys_IsHeld, (uint8_t *self, int32_t idx)) {
    if (FIELD(uint8_t, self, 0x5c8) == 0) {
        uint8_t *endp = self + (idx + 5) * 0x10;
        uint32_t cur = FIELD(uint32_t, self, idx * 0x10 + 0x4c);
        if (cur != FIELD(uint32_t, endp, 0)) {
            do {
                uint32_t p = FIELD(uint32_t, cur, 4);
                uint32_t obj = FIELD(uint32_t, p, 0);
                uint32_t arg = FIELD(uint32_t, p, 4);
                uint32_t vt = FIELD(uint32_t, obj, 0);
                uint32_t r = CALL_THIS(FIELD(uint32_t, vt, 8), obj, arg);
                if ((r & 0xff) != 0) {
                    return 1;
                }
                cur += 8;
            } while (cur != FIELD(uint32_t, endp, 0));
        }
    }
    return 0;
}
