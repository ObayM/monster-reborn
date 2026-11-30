#include "../decomp.h"

/* hit-test: picks an item index, then sets this+0xbc to 1 if point (x,y) lies inside its rect, else 0 */
GAME_FN(0x447d80, THISCALL, uint32_t, sub_447d80_447d80, (uint32_t self, int32_t x, int32_t y)) {
    int32_t idx = 0, w, h;
    uint32_t sub = self + 0x10;
    uint32_t obj60 = FIELD(uint32_t, self, 0x60);
    uint32_t eax;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj60, 0), 0), obj60, &idx);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, sub, 0), 8), sub, idx, -1);
    FIELD(uint32_t, FIELD(uint32_t, sub, 0x28), idx * 4) = 0;
    {
        uint32_t o = FIELD(uint32_t, FIELD(uint32_t, sub, 0x60), idx * 8 + 4);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 0x38), o, &w, &h);
    }
    eax = FIELD(uint32_t, self, 0xac);
    if (x > (int32_t)eax) {
        eax += (uint32_t)w;
        if (x < (int32_t)eax) {
            eax = FIELD(uint32_t, self, 0xb4);
            if (y > (int32_t)eax) {
                eax += (uint32_t)h;
                if (y < (int32_t)eax) {
                    FIELD(uint8_t, self, 0xbc) = 1;
                    return (eax & 0xffffff00u) | 1;
                }
            }
        }
    }
    FIELD(uint8_t, self, 0xbc) = 0;
    return eax & 0xffffff00u;
}
