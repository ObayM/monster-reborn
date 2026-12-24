#include "../decomp.h"

/* conditionally calls sub_578860 and returns EAX masked by xor ax,ax */
GAME_FN(0x586260, CDECLCALL, uint32_t, sub_586260_586260, (uint32_t param)) {
    uint32_t result = param;
    if ((FIELD(uint8_t, (uint8_t *)param, 0x4) & 0x4) == 0) {
        uint32_t sel = FIELD(uint8_t, (uint8_t *)param, 0x2) & 1u;
        result = CALL_CDECL(0x578860u, 1u - sel, 3, 1);
    }
    return result & 0xffff0000u;
}
