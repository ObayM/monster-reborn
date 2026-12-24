#include "../decomp.h"

/* validates a record against a table and lookup helper */
GAME_FN(0x57ffd0, CDECLCALL, uint32_t, sub_57ffd0_57ffd0, (uint8_t *param_1, uint32_t param_2, int32_t param_3)) {
    uint8_t flag;
    uint32_t word;
    uint32_t sel;
    uint32_t idx;
    uint32_t table_index;
    uint8_t *table;

    (void)param_2;

    if (param_3 != 0) {
        return 0;
    }

    flag = GAME_VAR(uint8_t, 0xa577fa);
    word = *(uint16_t *)(param_1 + 2);

    if ((((uint8_t)word ^ flag) & 1) != 0) {
        return 1;
    }
    if ((flag & 0xe) != 2) {
        return 1;
    }

    sel = word & 1;
    idx = (word >> 1) & 0x1f;
    table_index = sel * 0xd44 + idx * 0x90;
    table = (uint8_t *)&GAME_VAR(uint8_t, 0xa55d7b);

    if ((table[table_index] & 2) != 0) {
        return 0;
    }

    if (CALL_CDECL(0x56a140, sel, sel, idx) == 0) {
        return 0;
    }
    return 1;
}
