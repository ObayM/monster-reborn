#include "../decomp.h"

/* hit-test dispatch over the UI panels of one side; sets the global at Cursor_CardObject to the object that accepts the point */
static inline uint8_t Hit_41e3d0(uint32_t obj, uint32_t a, uint32_t b) {
    uint32_t vt = FIELD(uint32_t, obj, 0);
    return (uint8_t)CALL_THIS(FIELD(uint32_t, vt, 0x14), obj, a, b);
}

GAME_FN(0x41e3d0, THISCALL, void, sub_41e3d0, (uint32_t self, uint32_t p2, int32_t p3)) {
    int32_t a, thr, x;
    uint32_t sel, base, obj, i, y;
    int32_t n;

    y = CALL64(sub_45c280, GAME_VAR(uint32_t, Duel_Seats) & 1, 0xd, 0) >> 32;
    a = GAME_VAR(int32_t, 0x5f3008);
    thr = (a / 2) + (int32_t)y;
    if (p3 < 300) {
        sel = (uint32_t)((uint8_t)~GAME_VAR(uint8_t, Duel_Seats)) & 1;
        x = 600 - p3;
    } else {
        sel = GAME_VAR(uint32_t, Duel_Seats) & 1;
        x = p3;
    }
    base = sel * 0x460 + self;

    if (x < thr) {
        obj = self + 0x3a0;
        for (n = 2; n != 0; n--) {
            if (Hit_41e3d0(obj, p2, (uint32_t)p3)) GAME_VAR(uint32_t, Cursor_CardObject) = obj;
            obj += 0x460;
        }
        obj = base + 0x160;
        if (Hit_41e3d0(obj, p2, (uint32_t)p3)) GAME_VAR(uint32_t, Cursor_CardObject) = obj;
        obj = base + 0x220;
        if (Hit_41e3d0(obj, p2, (uint32_t)p3)) GAME_VAR(uint32_t, Cursor_CardObject) = obj;
        obj = base + 0x2e0;
        if (Hit_41e3d0(obj, p2, (uint32_t)p3)) GAME_VAR(uint32_t, Cursor_CardObject) = obj;
        for (i = 0; (int32_t)i < 16; i++) {
            uint32_t o = FIELD(uint32_t, base, 0x14 + i * 0x10);
            if (o != 0 && Hit_41e3d0(o, p2, (uint32_t)p3)) {
                GAME_VAR(uint32_t, Cursor_CardObject) = FIELD(uint32_t, base, i * 0x10 + 0x14);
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
            if (Hit_41e3d0(o, p2, (uint32_t)p3)) {
                GAME_VAR(uint32_t, Cursor_CardObject) = FIELD(uint32_t, FIELD(uint32_t, base, 4), (uint32_t)n * 0x10 + 4);
                return;
            }
            n--;
        }
        obj = base + 0x160;
        if (Hit_41e3d0(obj, p2, (uint32_t)p3)) GAME_VAR(uint32_t, Cursor_CardObject) = obj;
        obj = base + 0x220;
        if (Hit_41e3d0(obj, p2, (uint32_t)p3)) GAME_VAR(uint32_t, Cursor_CardObject) = obj;
    }
}
