#include "../decomp.h"

/* checks whether a (side, index) placement is valid using per-map tables and a special-case rule */
GAME_FN(0x57a570, CDECLCALL, uint32_t, sub_57a570, (uint8_t *param_1, uint32_t param_2)) {
    uint8_t *base = (uint8_t *)&GAME_VAR(uint8_t, Place_Card);
    uint32_t idx = (param_2 >> 8) & 0xff;
    uint32_t side = param_2 & 0xff;
    uint32_t off;
    uint32_t r;
    uint32_t b;

    if ((int32_t)idx >= 5) return 0;
    if (side == (uint32_t)(param_1[2] & 1)) return 0;
    off = idx * 0x90u + (side & 1u) * 0xd44u;
    if ((FIELD(uint32_t, base, off) & 0xfffu) == 0) return 0;
    r = CALL(Place_CanBeTargeted, side, idx);
    if (r == 0) return 0;
    b = CALL(Card_Type, (r & 0xffff0000u) | (uint32_t)(*(uint16_t *)param_1));
    if ((b & 0xffffu) == 0x16u) {
        if (CALL(Monster_IgnoresSpells, side, idx) != 0) return 0;
    }
    return (uint32_t)(FIELD(uint8_t, base, off + 6u) & 1u);
}
