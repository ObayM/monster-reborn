#include "../decomp.h"

/* Checks whether a side/index pair is a legal candidate against the global record table */
GAME_FN(0x57a630, CDECLCALL, uint32_t, sub_57a630_57a630, (uint32_t param_1, uint32_t param_2)) {
    uint32_t side = param_2 & 0xff;
    uint32_t idx = (param_2 >> 8) & 0xff;
    uint32_t bit = side & 1;
    uint32_t off = idx * 0x90 + bit * 0xd44;
    uint8_t *base = (uint8_t *)&GAME_VAR(uint8_t, 0xa55d74);

    if ((*(uint32_t *)(base + off) & 0xfff) == 0) {
        return 0;
    }
    if ((*(uint8_t *)(base + off + 6) & 2) == 0) {
        return 0;
    }

    if ((int32_t)CALL_CDECL(0x56f690, side, idx) > 1000) {
        return 0;
    }

    if (CALL_CDECL(0x56c510, side, idx) == 0) {
        return 0;
    }

    uint32_t v = *(uint16_t *)(param_1 + 2);
    if (side == (v & 1) && idx == ((v >> 1) & 0x1f)) {
        return 0;
    }

    return 1;
}
