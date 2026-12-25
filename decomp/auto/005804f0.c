#include "../decomp.h"

/* Checks a card/field's flags, table data, side ownership, and ID-dependent value thresholds. */
GAME_FN(0x5804f0, CDECLCALL, uint32_t, sub_5804f0, (uint8_t *p))
{
    uint32_t w10 = FIELD(uint16_t, p, 0x10);
    uint32_t idx = (w10 >> 9) & 0xf;
    uint32_t side = (w10 >> 8) & 1;
    uint32_t flags = FIELD(uint16_t, p, 0x2) & 0xfc0;
    uint32_t off;
    uint8_t *base;

    if (flags != 0x140 && flags != 0x180)
        return 0;

    off = idx * 0x90u + side * 0xd44u;
    base = (uint8_t *)&GAME_VAR(uint8_t, Place_Card);

    if ((*(uint32_t *)(base + off) & 0xfffu) == 0)
        return 0;
    if ((base[off + 6] & 2u) == 0)
        return 0;

    if (CALL(Place_CanBeTargeted, side, idx) == 0)
        return 0;

    if (side == (FIELD(uint16_t, p, 0x2) & 1u))
        return 0;

    {
        uint32_t id = CALL(Card_Kind, (uint32_t)FIELD(uint16_t, p, 0)) & 0xffffu;
        uint32_t v;

        if (id == 0x2a8u) {
            v = CALL(Monster_Defense, side, idx);
            return (int32_t)v <= 500;
        }
        if (id == 0x2a9u) {
            v = CALL(Monster_Attack, side, idx);
            return (int32_t)v <= 500;
        }
        if (id == 0x3eau) {
            v = CALL(Monster_Attack, side, idx);
            return (int32_t)v >= 1000;
        }
        return 0;
    }
}
