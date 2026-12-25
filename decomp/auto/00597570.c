#include "../decomp.h"

GAME_FN(0x597570, CDECLCALL, uint32_t, Ask_SpellOrTrap, (void *obj, uint32_t arg)) {
    uint32_t selector = (((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3);
    uint32_t bit = ((uint8_t *)obj)[2] & 1;

    if ((selector >> bit) & 1) {
        return CALL(Cpu_AskTarget, obj, arg, 0x1d4);
    }
    return CALL(Ask_PickTarget, obj, arg);
}
