#include "../decomp.h"

/* returns the high 16 bits of the input pointer, or of Duel_ChangeFlag's result when flag bit 2 is unset */
GAME_FN(0x586b10, CDECLCALL, uint32_t, sub_586b10, (uint32_t param)) {
    uint32_t eax = param;
    if ((*(uint8_t *)(param + 4) & 4) == 0) {
        eax = CALL(Duel_ChangeFlag, 0x14, 1);
    }
    eax &= 0xffff0000u;
    return eax;
}
