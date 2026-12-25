#include "../decomp.h"

/* sets a busy flag (bit 1) on a per-slot record while calling the worker Duel_CalcCardValue, unless already set */
GAME_FN(0x5add60, CDECLCALL, void, Slot_CallGuarded, (uint32_t a, uint32_t b, uint32_t c)) {
    volatile uint16_t *flags = (volatile uint16_t *)(0xa55d7a + (a & 1) * 0xd44 + b * 0x90);
    if ((*flags & 2) == 0) {
        *flags = (uint16_t)(*flags | 2);
        CALL(Duel_CalcCardValue, a, b, c);
        *flags = (uint16_t)(*flags & 0xfffd);
        return;
    }
    CALL(Duel_CalcCardValue, a, b, c);
}
