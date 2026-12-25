#include "../decomp.h"

/* looks up an entry pointer in a 0x460-byte per-player record (table at Duel_CardViews) by slot index */
GAME_FN(0x41cee0, CDECLCALL, int32_t, CardViews_Get, (int32_t a, int32_t kind, uint32_t idx)) {
    uint32_t base = Duel_CardViews + (uint32_t)a * 0x460u;
    if (kind == 0xb) {
        uint32_t p = FIELD(uint32_t, base, 4);
        if (p != 0) {
            int32_t cnt = (int32_t)(FIELD(uint32_t, base, 8) - p) >> 4;
            if (idx < (uint32_t)cnt) {
                uint32_t r = FIELD(uint32_t, p + (idx << 4), 4);
                if (r != 0) return (int32_t)r;
            }
        }
        return 0;
    }
    if (kind > 0xa) return 0;
    {
        int32_t sum = kind + (int32_t)idx;
        int32_t n;
        if (sum <= 10) {
            n = sum + 1;
        } else if ((int32_t)idx < 0x10) {
            n = kind + 1;
        } else {
            n = kind + 0x11;
        }
        return (int32_t)FIELD(uint32_t, base + ((uint32_t)n << 4), 4);
    }
}
