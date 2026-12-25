#include "../decomp.h"

/* dispatches two commands derived from the object's fields and a global, then returns zero in AX */
GAME_FN(0x58ee90, CDECLCALL, uint16_t, sub_58ee90, (uint8_t *param)) {
    uint32_t prev;
    uint32_t carry_high;
    int32_t i;

    if ((param[4] & 4) != 0) {
        return 0;
    }

    prev = 0;
    carry_high = 0;
    for (i = 0; i < 2; i++) {
        uint8_t al = (uint8_t)(GAME_VAR(uint8_t, Duel_Turn) + 2);
        uint8_t cl = (uint8_t)(param[2] & 1);
        uint32_t cmd;
        uint32_t word_arg;

        al = (uint8_t)(al << 1);
        al = (uint8_t)(al + cl);

        cmd = ((uint32_t)al << 8) | 0x0du;
        word_arg = (carry_high & 0xffff0000u) | (uint32_t)FIELD(uint16_t, param, 0);

        prev = CALL(Dispatch_579790, (uint32_t)i, word_arg, cmd);
        carry_high = prev;
    }

    return prev & 0xffff0000u;
}
