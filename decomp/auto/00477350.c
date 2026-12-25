#include "../decomp.h"

/* sets a normalized rectangle (x1,y1,x2,y2) and a value on an object, flagging whether it is non-degenerate */
GAME_FN(0x477350, THISCALL, void, DashRect_SetRect, (uint32_t self, int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t val)) {
    int32_t minx = x1, maxx = x2;
    int32_t miny = y1, maxy = y2;
    if (x1 > x2) {
        minx = x2;
        maxx = x1;
    }
    if (y1 > y2) {
        miny = y2;
        maxy = y1;
    }
    FIELD(uint32_t, self, 0xc) = val;
    FIELD(int32_t, self, 0x134) = minx;
    FIELD(int32_t, self, 0x138) = miny;
    FIELD(int32_t, self, 0x13c) = maxx;
    FIELD(int32_t, self, 0x140) = maxy;
    if (miny != maxy && minx != maxx) {
        FIELD(uint32_t, self, 0x144) = 1;
        FIELD(uint8_t, self, 4) = 1;
        return;
    }
    FIELD(uint32_t, self, 0x144) = 0;
    FIELD(uint8_t, self, 4) = 1;
}
