#include "../decomp.h"

/* slot 0x14 of a pile or card view: does it contain this point? */
static inline uint8_t Hit_41e3d0(uint32_t obj, uint32_t x, uint32_t y) {
    return (uint8_t)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x14), obj, x, y);
}

/* Finds what lies under a point and stores it in Cursor_CardObject */
GAME_FN(0x41e3d0, THISCALL, void, CardViews_HitTest, (uint32_t self, uint32_t point_x, int32_t point_y)) {
    int32_t top_row, x;
    uint32_t side, base, obj, i, zone_y;
    int32_t n;

    zone_y = CALL64(Place_GetZonePos, GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1, 0xd, 0) >> 32;
    top_row = (CardArt_MiniHeight / 2) + (int32_t)zone_y;
    if (point_y < 300) {
        side = (uint32_t)((uint8_t)~Duel_Seats) & 1;
        x = 600 - point_y;
    } else {
        side = GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1;
        x = point_y;
    }
    base = side * 0x460 + self;

    if (x < top_row) {
        obj = self + 0x3a0;
        for (n = 2; n != 0; n--) {
            if (Hit_41e3d0(obj, point_x, point_y)) Cursor_CardObject = obj;
            obj += 0x460;
        }
        obj = base + 0x160;
        if (Hit_41e3d0(obj, point_x, point_y)) Cursor_CardObject = obj;
        obj = base + 0x220;
        if (Hit_41e3d0(obj, point_x, point_y)) Cursor_CardObject = obj;
        obj = base + 0x2e0;
        if (Hit_41e3d0(obj, point_x, point_y)) Cursor_CardObject = obj;
        for (i = 0; (int32_t)i < 16; i++) {
            uint32_t o = FIELD(uint32_t, base, 0x14 + i * 0x10);
            if (o != 0 && Hit_41e3d0(o, point_x, point_y)) {
                Cursor_CardObject = FIELD(uint32_t, base, i * 0x10 + 0x14);
                return;
            }
        }
        return;
    }

    if (x < 600) {
        uint32_t beg = FIELD(uint32_t, base, 4);
        if (beg == 0) n = 0;
        else n = (int32_t)(FIELD(uint32_t, base, 8) - beg) >> 4;
        n--;
        while (n >= 0) {
            uint32_t o = FIELD(uint32_t, FIELD(uint32_t, base, 4), (uint32_t)n * 0x10 + 4);
            if (Hit_41e3d0(o, point_x, point_y)) {
                Cursor_CardObject = FIELD(uint32_t, FIELD(uint32_t, base, 4), (uint32_t)n * 0x10 + 4);
                return;
            }
            n--;
        }
        obj = base + 0x160;
        if (Hit_41e3d0(obj, point_x, point_y)) Cursor_CardObject = obj;
        obj = base + 0x220;
        if (Hit_41e3d0(obj, point_x, point_y)) Cursor_CardObject = obj;
    }
}
