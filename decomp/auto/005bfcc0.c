#include "../decomp.h"

/* stores a 16-bit value in a global, then calls 0x5bdbd0 with three globals */
GAME_FN(0x5bfcc0, CDECLCALL, uint32_t, sub_5bfcc0_5bfcc0, (uint32_t param_1)) {
    GAME_VAR(uint16_t, 0xa558b4) = (uint16_t)param_1;
    return CALL_CDECL(0x5bdbd0, GAME_VAR(uint32_t, 0xa55044), GAME_VAR(uint32_t, 0xa55048), GAME_VAR(uint32_t, 0xa5504c));
}
