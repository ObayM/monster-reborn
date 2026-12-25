#include "../decomp.h"

GAME_FN(0x5b6e10, CDECLCALL, uint32_t, Cpu_StepShowMain, (void)) {
    uint16_t v = GAME_VAR(uint16_t, ADDR(Duel_Phase));
    uint16_t event = (uint16_t)((uint16_t)(v << 15) | 0x52);
    (void)CALL(Event_Post, (uint32_t)event, 0, 0, 0);
    return 1;
}
