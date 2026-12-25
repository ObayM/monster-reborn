#include "../decomp.h"

GAME_FN(0x57b1f0, CDECLCALL, uint32_t, Target_OpponentsFaceUp, (void *param_1, uint32_t param_2)) {
    uint32_t idx = (param_2 >> 8) & 0xff;
    uint32_t side = param_2 & 0xff;
    uint32_t off;
    uint32_t result;
    uint8_t *base = (uint8_t *)&GAME_VAR(uint8_t, ADDR(Place_Card));

    if (idx >= 5)
        return 0;

    if ((*((uint8_t *)param_1 + 2) & 1) == side)
        return 0;

    off = (side & 1) * 0x351 * 4 + idx * 0x90;

    if ((*(uint32_t *)(base + off) & 0xfff) == 0)
        return 0;

    result = CALL(Place_CanBeTargeted, side, idx);
    if (result == 0)
        return 0;

    return ((*(uint8_t *)(base + off + 6) >> 1) & 1);
}
