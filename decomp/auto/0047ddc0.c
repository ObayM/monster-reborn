#include "../decomp.h"

/* checks whether point (x, y) lies inside a rectangle derived from entry `idx` (packed as x*1000+y, sized by a callee) */
GAME_FN(0x47ddc0, THISCALL, uint32_t, sub_47ddc0_47ddc0, (uint8_t *self, int32_t x, int32_t y, int32_t idx)) {
    uint8_t *sub = self + 0x37c;
    int32_t packed = FIELD(int32_t, FIELD(uint8_t *, self, 0x384) + idx * 8, 4);
    int32_t size[2];
    uint8_t *obj;
    int32_t base;
    int32_t rem;

    size[0] = 0;
    size[1] = 0;

    {
        uint8_t *o = FIELD(uint8_t *, sub, 0x50);
        CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, o, 0), 0), o, &idx);
    }
    CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, sub, 0), 8), sub, idx, -1);
    FIELD(uint32_t, FIELD(uint8_t *, sub, 0x28), idx * 4) = 0;
    obj = FIELD(uint8_t *, FIELD(uint8_t *, sub, 0x60) + idx * 8, 4);
    CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, obj, 0), 0x38), obj, &size[0], &size[1]);

    base = packed / 1000;
    if (x < base) return 0;
    if (x >= base + size[0]) return 0;
    rem = packed % 1000;
    if (y < rem) return 0;
    if (y >= rem + size[1]) return 0;
    return 1;
}
