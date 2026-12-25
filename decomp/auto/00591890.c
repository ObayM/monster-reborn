#include "../decomp.h"

/* if flag bit 2 at +4 is clear, dispatch (byte@2 & 1, word@0, 3); returns EAX with low 16 bits cleared */
GAME_FN(0x591890, CDECLCALL, uint32_t, sub_591890, (uint8_t *param)) {
    uint32_t eax = (uint32_t)param;
    if ((param[4] & 0x4) == 0) {
        eax = CALL(Dispatch_579790, (uint32_t)(param[2] & 1), (uint32_t)*(uint16_t *)param, 3);
    }
    return eax & 0xffff0000u;
}
