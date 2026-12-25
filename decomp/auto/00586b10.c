#include "../decomp.h"

GAME_FN(0x586b10, CDECLCALL, uint32_t, Run_ReverseTrap, (uint32_t param)) {
    uint32_t eax = param;
    if ((*(uint8_t *)(param + 4) & 4) == 0) {
        eax = CALL(Duel_ChangeFlag, 0x14, 1);
    }
    eax &= 0xffff0000u;
    return eax;
}
