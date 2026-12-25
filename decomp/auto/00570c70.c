#include "../decomp.h"

/* taken with Graverobber */
GAME_FN(0x570c70, CDECLCALL, int32_t, Player_FindStolenCard, (uint32_t param_1, uint32_t param_2)) {
    uint32_t bank = param_1 & 1;
    uint32_t base = bank * 0xd44;
    uint8_t *p = (uint8_t *)(ADDR(Player_MarkKind) + base);
    uint16_t key = (uint16_t)param_2;
    int32_t i = 0;

    if (*(uint16_t *)(ADDR(Player_MarkCount) + base) == 0) {
        return 0;
    }

    for (;;) {
        if ((p[0] & 0xf) == 3) {
            uint16_t id = (uint16_t)CALL(Card_FromKind, 0x443);
            if (*(uint16_t *)(p - 0x40) == id) {
                uint16_t v = (uint16_t)p[1];
                if (v == key) {
                    return i + 1;
                }
            }
        }
        i++;
        uint16_t count = *(uint16_t *)(ADDR(Player_MarkCount) + base);
        p += 2;
        if (!(i < (int32_t)count)) {
            break;
        }
    }
    return 0;
}
