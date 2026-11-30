#include "../decomp.h"

/* dispatches on the global mode at 0xa55048 and calls the matching handler */
GAME_FN(0x5a0150, CDECLCALL, uint32_t, sub_5a0150, (uint32_t param_1)) {
    uint32_t mode = GAME_VAR(uint32_t, 0xa55048);
    uint32_t esi = 0;
    uint32_t eax = mode;

    if (mode > 0xf) {
        return mode & 0xffff0000u;
    }
    switch (mode) {
    case 0:
        if ((uint16_t)param_1 == 0) return param_1;
        return CALL_CDECL(0x5a0530, param_1, GAME_VAR(uint32_t, 0xa55044), GAME_VAR(uint32_t, 0xa5504c));
    case 5:
        if ((uint16_t)param_1 == 0) return param_1;
        return CALL_CDECL(0x5a08f0, param_1, GAME_VAR(uint32_t, 0xa55044), GAME_VAR(uint32_t, 0xa5504c));
    case 10:
        if ((uint16_t)param_1 == 0) return param_1;
        return CALL_CDECL(0x5a08f0, param_1, GAME_VAR(uint32_t, 0xa55044), 5);
    case 0xb:
        if ((uint16_t)param_1 == 0) return param_1;
        return CALL_CDECL(0x5a02a0, param_1, GAME_VAR(uint32_t, 0xa55044), GAME_VAR(uint32_t, 0xa5504c));
    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf: {
        esi = CALL_CDECL(0x5a0010, GAME_VAR(uint32_t, 0xa55044), GAME_VAR(uint32_t, 0xa55048));
        eax = CALL_CDECL(0x5a0070, 0, GAME_VAR(uint32_t, 0xa55044), GAME_VAR(uint32_t, 0xa55048));
        esi |= eax;
        eax = GAME_VAR(uint32_t, 0xa54e5c) & 1;
        if (GAME_VAR(uint32_t, 0xa55044) == eax && GAME_VAR(uint32_t, 0xa55048) == 0xd) {
            if ((uint16_t)esi != 0) {
                esi |= 0x100;
            } else {
                eax = CALL_CDECL(0x5aa480);
                if (eax != 0) {
                    esi |= 0x100;
                }
            }
        }
        return (eax & 0xffff0000u) | (esi & 0xffffu);
    }
    default:
        return 0;
    }
}
