#include "../decomp.h"

/* looks up a 32-bit table entry by index (0-15) and passes it to two helpers; returns 1 on success, 0 if disabled or out of range */
GAME_FN(0x5c0390, CDECLCALL, uint32_t, sub_5c0390_5c0390, (uint32_t param_1)) {
    uint32_t slot;
    if (GAME_VAR(uint8_t, 0xa53878) == 0) {
        return 0;
    }
    if ((uint8_t)param_1 > 0xf) {
        return 0;
    }
    slot = GAME_VAR(uint32_t, 0x5f09c0 + (param_1 & 0xff) * 4);
    CALL_CDECL(0x5c06a0, &slot);
    CALL_CDECL(0x5c1360, &slot);
    return 1;
}
