#include "../decomp.h"

/* three-state update routine (0->1->2), polling subcomponent init/update and posting an event */
GAME_FN(0x5b7a50, CDECLCALL, uint32_t, sub_5b7a50, (void)) {
    uint8_t state = GAME_VAR(uint8_t, 0xa579a2);

    if (state == 0) {
        uint32_t sel = GAME_VAR(uint8_t, 0xa577fa) & 1;
        GAME_VAR(uint16_t, 0xa55d70 + sel * 0xd44) = 0;
        if (CALL_CDECL(0x5a0dd0, GAME_VAR(uint8_t, 0xa577fa) & 1) == 0)
            return 1;
        if (CALL_CDECL(0x5b1310, GAME_VAR(uint8_t, 0xa577fa) & 1) == 0)
            return 1;
        if (CALL_CDECL(0x5b6660, GAME_VAR(uint8_t, 0xa577fa) & 1) != 0)
            return 0;
        GAME_VAR(uint16_t, 0xa577fa) &= 0xff;
        GAME_VAR(uint16_t, 0xa577fc) &= 0xff00;
    } else if (state == 1) {
        if (CALL_CDECL(0x5a4090, GAME_VAR(uint8_t, 0xa577fa) & 1) == 0)
            return 0;
    } else if (state == 2) {
        uint16_t w = GAME_VAR(uint16_t, 0xa577fa);
        uint16_t ax = (uint16_t)(w << 15);
        ax |= 0x54;
        CALL_CDECL(0x5b9170, (uint32_t)ax, 0, 0, 0);
        return 1;
    } else {
        return 0;
    }

    {
        uint32_t al = GAME_VAR(uint8_t, 0xa579a2);
        uint32_t dx = ((al + 1) ^ al) & 0xff;
        GAME_VAR(uint16_t, 0xa579a2) ^= (uint16_t)dx;
    }
    return 0;
}
