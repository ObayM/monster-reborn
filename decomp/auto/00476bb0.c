#include "../decomp.h"

/* handles a UI event: kind 0 redraws a status panel, kind 1 updates a list entry */
GAME_FN(0x476bb0, THISCALL, uint32_t, SideBalance_SetPanel, (uint32_t self, uint32_t a, uint32_t b)) {
    uint8_t *s = (uint8_t *)self;

    if (a == 0) {
        uint32_t surface = (uint32_t)(s + 0xa8) + (*(uint32_t *)(s + 0x228) << 7);
        uint32_t src = CALL(ImageList_Get, (uint32_t)(s + 0x10), b);
        CALL(Surface_BlitConvert, surface, src, 0u, 0u, 0u, 0u, 0u);
        if (b == 2) {
            *(uint32_t *)(s + 0x3e0) = 0x35;
            *(uint32_t *)(s + 0x3e4) = 0x28;
            *(uint8_t *)(s + 0x2dc) = 1;
            return 0;
        }
        if (b == 3) {
            *(uint8_t *)(s + 0x2dc) = 0;
            return 0;
        }
        if (b == 4) {
            *(uint32_t *)(s + 0x3e0) = 0x35;
            *(uint32_t *)(s + 0x3e4) = 0x97;
            *(uint8_t *)(s + 0x2dc) = 1;
            return 0;
        }
        return b - 4;
    }

    if (a == 1) {
        uint32_t slot = b;
        uint32_t obj = *(uint32_t *)(s + 0x60);
        uint32_t vtbl = *(uint32_t *)obj;
        CALL_THIS(*(uint32_t *)vtbl, obj, (uint32_t)&slot);
        uint32_t v = slot;
        uint32_t vtbl2 = *(uint32_t *)(s + 0x10);
        CALL_THIS(*(uint32_t *)(vtbl2 + 8), (uint32_t)(s + 0x10), v, 0xffffffffu);
        uint32_t arr = *(uint32_t *)(s + 0x38);
        *(uint32_t *)(arr + slot * 4) = 0;
        uint32_t tbl = *(uint32_t *)(s + 0x70);
        uint32_t src = *(uint32_t *)(tbl + slot * 8 + 4);
        uint32_t surface = (uint32_t)(s + 0xa8) + (*(uint32_t *)(s + 0x22c) << 7);
        CALL(Surface_BlitConvert, surface, src, 0u, 0u, 0u, 0u, 0u);
        if (b == 5) {
            *(uint32_t *)(s + 0x3e8) = 0x37;
            *(uint32_t *)(s + 0x3ec) = 0x2d;
            *(uint8_t *)(s + 0x3b4) = 1;
            return 0;
        }
        if (b == 6) {
            *(uint8_t *)(s + 0x3b4) = 0;
            return 0;
        }
        if (b == 7) {
            *(uint32_t *)(s + 0x3e8) = 0x37;
            *(uint32_t *)(s + 0x3ec) = 0x93;
            *(uint8_t *)(s + 0x3b4) = 1;
            return 0;
        }
        return b - 7;
    }

    return a - 1;
}
