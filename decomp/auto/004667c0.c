#include "../decomp.h"

/* handles a message: for code 3, lays out the child objects in the list at this+0x54 in a column; otherwise forwards to DeckTable_ArrangeRow */
GAME_FN(0x4667c0, THISCALL, void, DeckTable_LayoutRow, (uint32_t self, int32_t msg)) {
    int32_t l0, l1;
    int32_t cnt, y, off, n;
    if (msg != 3) {
        CALL(DeckTable_ArrangeRow, self, msg, 0, 0);
        return;
    }
    if (FIELD(uint32_t, self, 0x54) == 0) return;
    if (((FIELD(uint32_t, self, 0x58) - FIELD(uint32_t, self, 0x54)) & 0xfffffff0u) == 0) return;
    {
        uint32_t obj = FIELD(uint32_t, FIELD(uint32_t, self, 0x54), 4);
        uint32_t arg;
        uint32_t r;
        if (FIELD(int32_t, obj, 0x74) > 0x7f)
            arg = FIELD(uint32_t, obj, 0x14);
        else
            arg = 0;
        r = CALL(ImageList_Get, (uint32_t)CardArt_MiniList, arg);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, r, 0), 0x38), r, (uint32_t)&l1, (uint32_t)&l0);
    }
    cnt = 0;
    off = 0;
    y = 0;
    for (;;) {
        uint32_t b = FIELD(uint32_t, self, 0x54);
        if (b != 0 && (int32_t)((FIELD(uint32_t, self, 0x58) - b) & 0xfffffff0u) >= 0xa0) {
            n = 10;
        } else if (b == 0) {
            n = 0;
        } else {
            n = ((int32_t)(FIELD(uint32_t, self, 0x58) - b)) >> 4;
        }
        if (cnt >= n) break;
        if (y < 0x226) {
            uint32_t o = FIELD(uint32_t, FIELD(uint32_t, self, 0x54) + off, 4);
            FIELD(uint8_t, o, 4) = 1;
        }
        {
            uint32_t o = FIELD(uint32_t, FIELD(uint32_t, self, 0x54) + off, 4);
            int32_t ny = l0 / 2 + y + GAME_VAR(int32_t, 0x5db694);
            int32_t nx;
            y += 0x37;
            nx = l1 / 2 + GAME_VAR(int32_t, 0x5db690);
            FIELD(uint32_t, o, 0x20) = 0;
            FIELD(uint8_t, o, 0x84) = 1;
            FIELD(int32_t, o, 0x5c) = nx;
            FIELD(int32_t, o, 0x54) = nx;
            FIELD(int32_t, o, 0x64) = nx;
            FIELD(int32_t, o, 0x60) = ny;
            FIELD(int32_t, o, 0x58) = ny;
            FIELD(int32_t, o, 0x68) = ny;
            FIELD(uint32_t, o, 0x80) = 0x100;
        }
        {
            uint32_t o = FIELD(uint32_t, FIELD(uint32_t, self, 0x54) + off, 4);
            cnt++;
            off += 0x10;
            FIELD(uint32_t, o, 0xc) = 0x7d4;
        }
    }
}
