#include "../decomp.h"

/* validates a packed descriptor word against the current selection state and calls Place_CanBeTargeted */
GAME_FN(0x57f6f0, CDECLCALL, uint32_t, sub_57f6f0, (uint8_t *param)) {
    uint16_t w = *(uint16_t *)(param + 2);
    uint32_t side;
    uint32_t idx;
    uint32_t dat;
    uint8_t *tbl;

    if ((w & 0xfc0) != 0x340) {
        return 0;
    }

    side = w & 1;
    idx = (w >> 1) & 0x1f;

    tbl = (uint8_t *)&GAME_VAR(uint8_t, Place_FlagsHigh);
    if ((tbl[idx * 0x90 + side * 0xd44] & 2) == 0) {
        return 0;
    }

    dat = GAME_VAR(uint32_t, Battle_State);

    if ((dat & 1) != 1 - side) {
        return 0;
    }
    if (((dat >> 1) & 1) != side) {
        return 0;
    }
    if (((dat >> 10) & 0xe) != (uint32_t)(w & 0x3e)) {
        return 0;
    }

    return CALL(Place_CanBeTargeted, dat & 1, (dat >> 8) & 7) != 0 ? 1 : 0;
}
