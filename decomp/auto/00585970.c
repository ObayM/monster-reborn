#include "../decomp.h"

/* checks state bits on an object and calls one of two handlers, returning only the upper half of EAX */
GAME_FN(0x585970, CDECLCALL, uint32_t, sub_585970, (uint32_t param_1)) {
    uint32_t eax;

    if ((FIELD(uint8_t, (void *)param_1, 4) & 4) != 0) {
        eax = param_1;
    } else {
        uint16_t state = FIELD(uint16_t, (void *)param_1, 2);
        if ((state & 0x3000) != 0x2000) {
            eax = CALL(Player_GainLife, (uint32_t)(state & 1), 3000);
        } else {
            eax = CALL(Player_LoseLife, (uint32_t)(state & 1), 5000);
        }
    }
    return eax & 0xffff0000;
}
