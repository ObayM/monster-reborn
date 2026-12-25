#include "../decomp.h"

/* updates a core randomization state global and clears bit 14 based on a threshold */
GAME_FN(0x40BA20, CDECLCALL, uint32_t, sub_40ba20, (void)) {
    uint32_t old = GAME_VAR(uint32_t, Command_State);
    uint32_t threshold = (uint32_t)GAME_VAR(uint16_t, Event_Arg1);
    uint32_t v = old ^ (((old + 1) ^ old) & 0x7F);

    GAME_VAR(uint32_t, Command_State) = v;
    if ((old & 0x7F) >= threshold) {
        v &= 0xFFFFBFFF;
        GAME_VAR(uint32_t, Command_State) = v;
    }
    return v;
}
