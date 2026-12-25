#include "../pictures.h"

/* handles message 3 by laying out the child objects at this+0x54 in a column, anything else goes to DeckTable_ArrangeRow */
GAME_FN(0x4667c0, THISCALL, void, DeckTable_LayoutRow, (uint32_t self, int32_t msg)) {
    int32_t height, width;
    int32_t count, y, offset, limit;
    if (msg != 3) {
        CALL(DeckTable_ArrangeRow, self, msg, 0, 0);
        return;
    }
    if (FIELD(uint32_t, self, 0x54) == 0) return;
    if (((FIELD(uint32_t, self, 0x58) - FIELD(uint32_t, self, 0x54)) & 0xfffffff0u) == 0) return;
    {
        uint32_t first_tile = FIELD(uint32_t, FIELD(uint32_t, self, 0x54), 4);
        uint32_t art;
        uint32_t picture;
        if (FIELD(int32_t, first_tile, 0x74) > 0x7f)
            art = FIELD(uint32_t, first_tile, 0x14);
        else
            art = 0;
        picture = CALL(ImageList_Get, (uint32_t)CardArt_MiniList, art);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, picture, 0), 0x38), picture, (uint32_t)&width, (uint32_t)&height);
    }
    count = 0;
    offset = 0;
    y = 0;
    for (;;) {
        uint32_t first = FIELD(uint32_t, self, 0x54);
        if (first != 0 && (int32_t)((FIELD(uint32_t, self, 0x58) - first) & 0xfffffff0u) >= 0xa0) {
            limit = 10;
        } else if (first == 0) {
            limit = 0;
        } else {
            limit = ((int32_t)(FIELD(uint32_t, self, 0x58) - first)) >> 4;
        }
        if (count >= limit) break;
        if (y < 0x226) {
            uint32_t tile = FIELD(uint32_t, FIELD(uint32_t, self, 0x54) + offset, 4);
            FIELD(uint8_t, tile, 4) = 1;
        }
        {
            uint32_t tile = FIELD(uint32_t, FIELD(uint32_t, self, 0x54) + offset, 4);
            int32_t ny = height / 2 + y + GAME_VAR(int32_t, 0x5db694);
            int32_t nx;
            y += 0x37;
            nx = width / 2 + GAME_VAR(int32_t, 0x5db690);
            FIELD(uint32_t, tile, 0x20) = 0;
            FIELD(uint8_t, tile, 0x84) = 1;
            FIELD(int32_t, tile, 0x5c) = nx;
            FIELD(int32_t, tile, 0x54) = nx;
            FIELD(int32_t, tile, 0x64) = nx;
            FIELD(int32_t, tile, 0x60) = ny;
            FIELD(int32_t, tile, 0x58) = ny;
            FIELD(int32_t, tile, 0x68) = ny;
            FIELD(uint32_t, tile, 0x80) = 0x100;
        }
        {
            uint32_t tile = FIELD(uint32_t, FIELD(uint32_t, self, 0x54) + offset, 4);
            count++;
            offset += 0x10;
            FIELD(uint32_t, tile, 0xc) = 0x7d4;
        }
    }
}
