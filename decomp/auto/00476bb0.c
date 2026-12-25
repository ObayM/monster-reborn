#include "../decomp.h"

/* handles a UI event: kind 0 redraws a status panel, kind 1 updates a list entry */
GAME_FN(0x476bb0, THISCALL, uint32_t, SideBalance_SetPanel, (uint32_t self, uint32_t kind, uint32_t entry)) {
    uint8_t *balance = (uint8_t *)self;

    if (kind == 0) {
        uint32_t surface = (uint32_t)(balance + 0xa8) + (*(uint32_t *)(balance + 0x228) << 7);
        uint32_t src = CALL(ImageList_Get, (uint32_t)(balance + 0x10), entry);
        CALL(Surface_BlitConvert, surface, src, 0u, 0u, 0u, 0u, 0u);
        if (entry == 2) {
            *(uint32_t *)(balance + 0x3e0) = 0x35;
            *(uint32_t *)(balance + 0x3e4) = 0x28;
            *(uint8_t *)(balance + 0x2dc) = 1;
            return 0;
        }
        if (entry == 3) {
            *(uint8_t *)(balance + 0x2dc) = 0;
            return 0;
        }
        if (entry == 4) {
            *(uint32_t *)(balance + 0x3e0) = 0x35;
            *(uint32_t *)(balance + 0x3e4) = 0x97;
            *(uint8_t *)(balance + 0x2dc) = 1;
            return 0;
        }
        return entry - 4;
    }

    if (kind == 1) {
        uint32_t slot = entry;
        uint32_t obj = *(uint32_t *)(balance + 0x60);
        uint32_t vtbl = *(uint32_t *)obj;
        CALL_THIS(*(uint32_t *)vtbl, obj, (uint32_t)&slot);
        uint32_t index = slot;
        uint32_t vtbl2 = *(uint32_t *)(balance + 0x10);
        CALL_THIS(*(uint32_t *)(vtbl2 + 8), (uint32_t)(balance + 0x10), index, 0xffffffffu);
        uint32_t ages = *(uint32_t *)(balance + 0x38);
        *(uint32_t *)(ages + slot * 4) = 0;
        uint32_t slots = *(uint32_t *)(balance + 0x70);
        uint32_t src = *(uint32_t *)(slots + slot * 8 + 4);
        uint32_t surface = (uint32_t)(balance + 0xa8) + (*(uint32_t *)(balance + 0x22c) << 7);
        CALL(Surface_BlitConvert, surface, src, 0u, 0u, 0u, 0u, 0u);
        if (entry == 5) {
            *(uint32_t *)(balance + 0x3e8) = 0x37;
            *(uint32_t *)(balance + 0x3ec) = 0x2d;
            *(uint8_t *)(balance + 0x3b4) = 1;
            return 0;
        }
        if (entry == 6) {
            *(uint8_t *)(balance + 0x3b4) = 0;
            return 0;
        }
        if (entry == 7) {
            *(uint32_t *)(balance + 0x3e8) = 0x37;
            *(uint32_t *)(balance + 0x3ec) = 0x93;
            *(uint8_t *)(balance + 0x3b4) = 1;
            return 0;
        }
        return entry - 7;
    }

    return kind - 1;
}
