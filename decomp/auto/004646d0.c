#include "../decomp.h"

/* destroys the 16-byte elements in four groups of three ranges, resets each range's end to its begin, then clears per-group fields */
static void DestroyRange_4646d0(uint32_t begin, uint32_t end) {
    uint32_t p;
    for (p = begin; p != end; p += 0x10) {
        uint32_t vtbl = *(uint32_t *)p;
        CALL_THIS(*(uint32_t *)vtbl, p, 0);
    }
}

GAME_FN(0x4646d0, THISCALL, void, DeckTable_Clear, (uint8_t *self)) {
    uint8_t *b = self + 0x28;
    uint8_t *q = self + 0x100;
    int n;
    for (n = 4; n != 0; n--) {
        uint32_t begin, end;

        begin = *(uint32_t *)(b - 4);
        end = *(uint32_t *)b;
        DestroyRange_4646d0(begin, end);
        *(uint32_t *)b = begin;

        begin = *(uint32_t *)(b + 0x4c);
        end = *(uint32_t *)(b + 0x50);
        DestroyRange_4646d0(begin, end);
        *(uint32_t *)(b + 0x50) = begin;

        begin = *(uint32_t *)(b + 0x8c);
        end = *(uint32_t *)(b + 0x90);
        DestroyRange_4646d0(begin, end);
        *(uint32_t *)(b + 0x90) = begin;

        b += 0x10;
        *(uint32_t *)(q - 0x10) = 0xffffffff;
        *(uint32_t *)q = 0;
        q += 4;
    }
    {
        int i;
        for (i = 0; i < 8; i++) {
            *(uint32_t *)(self + 0x8cc + i * 4) = 0;
        }
    }
}
