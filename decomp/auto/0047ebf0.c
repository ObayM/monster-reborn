#include "../decomp.h"

/* sends two status values (indexed by field 0x42c/0x43c state) to a sink object and to a table through virtual calls */
GAME_FN(0x47ebf0, THISCALL, void, sub_47ebf0_47ebf0, (uint8_t *self, uint32_t *sink)) {
    if (FIELD(uint8_t, self, 0x43d) == 0)
        return;

    uint32_t a;
    if (FIELD(uint8_t, self, 0x43c) == 0)
        a = 2;
    else
        a = (FIELD(int32_t, self, 0x42c) == -3);

    int32_t val = FIELD(int32_t, FIELD(uint8_t *, self, 0x384), a * 8 + 0x6c);
    uint8_t *obj = FIELD(uint8_t *, self, 0x3cc);
    uint8_t *sub = self + 0x37c;
    uint32_t loc[2];
    loc[0] = a + 0xd;
    loc[1] = (uint32_t)val;
    CALL_THIS(FIELD(uint32_t *, obj, 0)[0], obj, loc);

    uint32_t idx = loc[0];
    CALL_THIS(FIELD(uint32_t *, sub, 0)[2], sub, idx, 0xffffffffu);
    idx = loc[0];
    FIELD(uint32_t, FIELD(uint8_t *, sub, 0x28), idx * 4) = 0;
    uint32_t *vt = (uint32_t *)sink[0];
    uint32_t x = FIELD(uint32_t, FIELD(uint8_t *, sub, 0x60), loc[0] * 8 + 4);
    CALL_THIS(vt[3], sink, x, (uint32_t)(val / 1000), (uint32_t)(val % 1000), 0, 0, 0);

    if (FIELD(uint8_t, self, 0x43c) != 0)
        a = 2;
    else
        a = (FIELD(int32_t, self, 0x42c) == -2);

    uint32_t loc2 = a + 0x10;
    int32_t val2 = FIELD(int32_t, FIELD(uint8_t *, self, 0x384), loc2 * 8 + 4);
    uint8_t *obj2 = FIELD(uint8_t *, sub, 0x50);
    CALL_THIS(FIELD(uint32_t *, obj2, 0)[0], obj2, &loc2);

    idx = loc2;
    CALL_THIS(FIELD(uint32_t *, sub, 0)[2], sub, idx, 0xffffffffu);
    idx = loc2;
    FIELD(uint32_t, FIELD(uint8_t *, sub, 0x28), idx * 4) = 0;
    uint8_t *tbl = FIELD(uint8_t *, sub, 0x60);
    vt = (uint32_t *)sink[0];
    x = FIELD(uint32_t, tbl, loc2 * 8 + 4);
    CALL_THIS(vt[3], sink, x, (uint32_t)(val2 / 1000), (uint32_t)(val2 % 1000), 0, 0, 0);
}
