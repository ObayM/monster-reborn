#include "../decomp.h"

GAME_FN(0x5a0070, CDECLCALL, uint32_t, Menu_CanUsePile, (uint32_t unused, uint32_t flag, uint32_t id)) {
    uint32_t found = CALL(EndPhase_FindSearchCard, unused, flag, id);
    return found != 0 ? 8 : 0;
}
