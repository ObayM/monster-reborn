#include "../decomp.h"

/* returns 1 if none of the five slot checks reports active, otherwise 0 */
GAME_FN(0x43b0c0, FASTCALL, uint8_t, DuelList_IsIdle, (void *self, uint32_t ctx)) {
    for (int i = 0; i < 5; ++i) {
        uint32_t obj = FIELD(uint32_t, self, 0x15c + i * 0x10);
        if (obj != 0) {
            uint32_t vtbl = FIELD(uint32_t, (void *)obj, 0x00);
            uint32_t fn = FIELD(uint32_t, (void *)vtbl, 0x04);
            if ((uint8_t)CALL_FAST(fn, obj, ctx) != 0)
                return 0;
        }
    }
    return 1;
}
