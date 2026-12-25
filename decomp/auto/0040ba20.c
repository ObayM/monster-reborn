#include "../decomp.h"

/* updates a core randomization state global and clears bit 14 based on a threshold */
GAME_FN(0x40BA20, CDECLCALL, uint32_t, Command_Wait, (void)) {
    uint32_t old = Command_State;
    uint32_t threshold = (uint32_t)Event_Arg1;
    uint32_t v = old ^ (((old + 1) ^ old) & 0x7F);

    Command_State = v;
    if ((old & 0x7F) >= threshold) {
        v &= 0xFFFFBFFF;
        Command_State = v;
    }
    return v;
}
