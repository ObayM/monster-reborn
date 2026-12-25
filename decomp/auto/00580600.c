#include "../decomp.h"

/* Checks a player flag and scans a per-flag table, calling 0x591d10 on each entry until one matches */
GAME_FN(0x580600, CDECLCALL, uint32_t, sub_580600, (uint32_t param_1)) {
    uint16_t flags;
    uint32_t flag;
    volatile uint16_t *count_word;
    volatile uint16_t *entry;
    uint32_t local_8[2];
    uint16_t w;
    int32_t i;

    flags = *(uint16_t *)(uintptr_t)(param_1 + 2);
    flag = (((uint32_t)flags >> 14) & 1) ^ ((uint32_t)flags & 1);

    if (CALL(Player_CanSpecialSummon, flag) == 0) {
        return 0;
    }

    if (flag == (GAME_VAR(uint32_t, Duel_Seats) & 1)) {
        CALL(sub_45e240, 0xe);
    }

    count_word = &GAME_VAR(uint16_t, Player_GraveCount) + flag * 0x6a2;
    entry = &GAME_VAR(uint16_t, Player_Fusion) + flag * 0x6a2;

    w = *count_word;
    if ((w & 0xff00) == 0) {
        return 0;
    }

    i = 0;
    for (;;) {
        uint16_t value = *entry;
        if (CALL(sub_591d10, flag, (uint32_t)value & 0xfff,
                       (uint32_t)(uintptr_t)local_8) != 0) {
            return 1;
        }

        w = *count_word;
        i++;
        entry += 2;

        if (!(i < (int32_t)((uint32_t)w >> 8))) {
            break;
        }
    }

    return 0;
}
