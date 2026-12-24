#include "../decomp.h"

/* returns a 16-bit status code (0, 0x7e or 0x80) based on global mode flags */
GAME_FN(0x585b10, CDECLCALL, uint16_t, sub_585b10, (uint32_t param_1)) {
    uint32_t bit;
    uint32_t v;

    if ((*(uint8_t *)(param_1 + 4) & 4) != 0) {
        return 0;
    }

    bit = (uint32_t)*(uint16_t *)(param_1 + 2) & 1;
    v = ((uint32_t)GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3;
    if (((v >> bit) & 1) != 0) {
        return 0;
    }

    v = (uint32_t)GAME_VAR(uint8_t, 0xa55c8a);
    if (v == 0x7e) {
        if (GAME_VAR(uint16_t, 0xa558b4) == 0) {
            return 0;
        }
        if ((GAME_VAR(uint32_t, 0xa54e54) & 0x102) != 0) {
            return 0x80;
        }
        if (CALL_CDECL(0x5aa440, 1) == 0) {
            return 0x7e;
        }
        if (CALL_CDECL(0x5aa480) == 0) {
            return 0x7e;
        }
        CALL_CDECL(0x5758a0, ((uint32_t)*(uint8_t *)(param_1 + 2) & 1),
                   GAME_VAR(uint32_t, 0xa5504c), 0);
        return 0x80;
    }
    if (v == 0x80) {
        if (*(uint8_t *)(0xa55d68 + bit * 0xd44) == 0) {
            return 0;
        }
        CALL_CDECL(0x5bf800, 0x1e);
        CALL_CDECL(0x5bf9a0, 1, 0);
        return 0x7e;
    }
    return 0;
}
