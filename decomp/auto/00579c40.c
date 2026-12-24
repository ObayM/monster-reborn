#include "../decomp.h"

/* checks side/target validity for some list entry and returns whether a table slot flag is set */
GAME_FN(0x579c40, CDECLCALL, uint32_t, sub_579c40_579c40, (uint8_t *param_1, uint32_t param_2))
{
    uint32_t low = param_2 & 0xff;
    uint32_t idx = (param_2 >> 8) & 0xff;

    if ((uint32_t)((*(uint8_t *)(param_1 + 2)) & 1) == low) {
        return 0;
    }
    if (idx >= 5) {
        return 0;
    }

    uint32_t r = CALL_CDECL(0x56c510, low, idx);
    if (r == 0) {
        return 0;
    }

    uint32_t v = (r & 0xffff0000u) | (uint32_t)(*(uint16_t *)param_1);
    uint32_t r2 = CALL_CDECL(0x4025d0, v);
    if ((uint16_t)r2 == 0x16) {
        uint32_t r3 = CALL_CDECL(0x56c460, low, idx);
        if (r3 != 0) {
            return 0;
        }
    }

    uint32_t s = low & 1;
    uint32_t val = *(uint32_t *)(0xa55d74u + idx * 0x24u * 4u + s * 0x351u * 4u);
    return (val & 0xfff) != 0 ? 1 : 0;
}
