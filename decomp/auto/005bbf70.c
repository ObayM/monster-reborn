#include "../decomp.h"

/* returns nonzero only if all of the five checks 0x10..0x14 pass on the argument */
GAME_FN(0x5bbf70, CDECLCALL, uint32_t, sub_5bbf70, (uint32_t a)) {
    if (CALL(Player_CountCardsWithId_56d2c0, a, 0x10) == 0) return 0;
    if (CALL(Player_CountCardsWithId_56d2c0, a, 0x11) == 0) return 0;
    if (CALL(Player_CountCardsWithId_56d2c0, a, 0x12) == 0) return 0;
    if (CALL(Player_CountCardsWithId_56d2c0, a, 0x13) == 0) return 0;
    return CALL(Player_CountCardsWithId_56d2c0, a, 0x14) != 0;
}
