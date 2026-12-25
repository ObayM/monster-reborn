#include "../decomp.h"

/* how many copies a deck may have */
GAME_FN(0x5be190, CDECLCALL, uint32_t, Card_GetLimit, (uint32_t idx)) {
    uint32_t id = CALL(Card_Kind, idx) & 0xffff;
    uint32_t entry = 0;
    uint32_t limits = ADDR(Card_Limits);        /* pairs of words: kind, then how many are allowed */
    for (;;) {
        if (id == FIELD(uint16_t, (void *)limits, 0)) {
            break;
        }
        limits += 4;
        entry++;
        if (!((int32_t)limits < STR(0x5efc64, "<FONT color=\"#808080\">"))) {
            return 3;
        }
    }
    if (Save_UseForbiddenList == 0 && FIELD(uint16_t, (void *)0x5efbce, entry * 4) == 0) {
        return 1;
    }
    return FIELD(uint16_t, (void *)0x5efbce, entry * 4);
}
