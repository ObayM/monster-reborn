#include "../decomp.h"

/* removes a table entry matching the key and clears a status flag bit */
GAME_FN(0x59ff50, CDECLCALL, void, sub_59ff50, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t found = CALL(EndPhase_FindSearchCard, param_1, param_2, param_3);
    if (found != 0) {
        CALL(Effect_Queue, found, 0, 0);
    }
    GAME_VAR(uint16_t, Menu_State) &= 0xfffd;
}
