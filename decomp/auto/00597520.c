#include "../decomp.h"

GAME_FN(0x597520, CDECLCALL, uint32_t, Ask_DarkSpiritOfTheSilent, (uint32_t obj, uint32_t arg)) {
    uint32_t sel = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3;
    uint32_t bit = (*(uint8_t *)(uintptr_t)(obj + 2)) & 1;
    if ((sel >> bit) & 1) {
        return CALL(Cpu_AskTarget, obj, arg, 0x5f9);
    }
    return CALL(Ask_PickTarget, obj, arg);
}
