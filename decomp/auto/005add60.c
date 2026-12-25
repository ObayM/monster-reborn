#include "../decomp.h"

GAME_FN(0x5add60, CDECLCALL, void, Monster_CalcStatsTurnedUp, (uint32_t a, uint32_t b, uint32_t c)) {
    volatile uint16_t *flags = (volatile uint16_t *)(ADDR(Place_Flags) + (a & 1) * 0xd44 + b * 0x90);
    if ((*flags & 2) == 0) {
        *flags = (uint16_t)(*flags | 2);
        CALL(Monster_CalcStats, a, b, c);
        *flags = (uint16_t)(*flags & 0xfffd);
        return;
    }
    CALL(Monster_CalcStats, a, b, c);
}
