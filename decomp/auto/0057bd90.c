#include "../decomp.h"

/* Checks an indexed table flag and record fields for a given sub-index. */
GAME_FN(0x57bd90, CDECLCALL, uint32_t, sub_57bd90, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t low = param_2 & 0xff;
    uint32_t high = (param_2 >> 8) & 0xff;
    uint32_t table_word = *(const uint16_t *)(Place_Card + high * 0x90u + (param_2 & 1u) * 0xd44u);
    uint32_t table_bits = table_word & 0xfff;

    if (CALL(Place_CanBeTargeted, low, high) == 0) {
        return 0;
    }

    if ((uint16_t)CALL(Card_Type, (uint32_t)FIELD(uint16_t, param_1, 0)) == 0x16) {
        if (CALL(Monster_IgnoresSpells, low, high) != 0) {
            return 0;
        }
    }

    if (low != (param_1[2] & 1u)) {
        return 0;
    }

    if ((int32_t)high >= 5) {
        return 0;
    }

    return table_bits != 0;
}
