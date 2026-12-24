#include "../decomp.h"

/* Applies a map/unit update based on flags in 0xa57840 and index param_1, then resets a global flag word */
GAME_FN(0x5a3a10, CDECLCALL, uint32_t, sub_5a3a10, (uint32_t param_1)) {
    uint32_t dat = GAME_VAR(uint32_t, 0xa57840);
    uint32_t uVar3 = ((dat & 0xffffu) >> 1) & 1u;
    uint32_t uVar2 = ((dat & 0xffffu) >> 0xb) & 7u;

    if (CALL_CDECL(0x56db30, uVar3, uVar2, 0x4b1) != 0) {
        uVar2 = (GAME_VAR(uint32_t, 0xa57840) >> 0xb) & 7u;
        CALL_CDECL(0x574900, uVar3, uVar2, 0x4b1, 0);
        uVar2 = (GAME_VAR(uint32_t, 0xa57840) >> 0xb) & 7u;
        if ((*(uint8_t *)(uintptr_t)(0xa55d7au + uVar2 * 0x90u + uVar3 * 0xd44u) & 1u) != 0) {
            uint16_t w = *(uint16_t *)(uintptr_t)(0xa57856u - (param_1 << 4));
            CALL_CDECL(0x578390, uVar3, (uint32_t)w, uVar2);
            uVar2 = (GAME_VAR(uint32_t, 0xa57840) >> 0xb) & 7u;
            CALL_CDECL(0x575190, uVar3, uVar2, 0, 0, 0);
        }
    }
    CALL_CDECL(0x5798f0, 0, 0);
    {
        uint8_t b = GAME_VAR(uint8_t, 0xa577fa);
        GAME_VAR(uint16_t, 0xa577fc) &= 0xff00u;
        GAME_VAR(uint16_t, 0xa577fa) = (uint16_t)(b | 0x100u);
    }
    return 0;
}
