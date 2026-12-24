#include "../decomp.h"

/* card-slot update: fast bit-test path with a lookup table, otherwise a 4-state machine */
GAME_FN(0x594200, CDECLCALL, int32_t, sub_594200, (uint16_t *param_1)) {
    uint32_t sel = param_1[1] & 1;
    uint32_t v = GAME_VAR(uint8_t, 0xa54e5c);

    if (((((v >> 1) & 3) >> sel) & 1) != 0) {
        uint32_t uVar4, uVar2, ebx;
        uint32_t tab;
        int32_t edi;
        uint32_t count;

        param_1[2] &= 0x1fff;
        if (CALL_CDECL(0x59dd20, param_1, 1 - sel) == 0)
            return -1;

        uVar4 = param_1[1] & 1;
        uVar2 = (param_1[1] >> 1) & 0x1f;
        tab = *(uint32_t *)((uint8_t *)0xa55d74 + uVar2 * 144 + uVar4 * 3396);
        ebx = 0;
        if ((tab & 0xfff) == param_1[0]) {
            CALL_CDECL(0x592a90, param_1, uVar4, uVar2);
            ebx = 1;
        }
        edi = -1;
        count = 2 - ebx;
        do {
            uint32_t b = param_1[1] & 1;
            edi = (int32_t)CALL_CDECL(0x5b0090, b, 1 - b, (uint32_t)edi, 1, 1);
            if (edi > -1) {
                uint32_t b2 = param_1[1] & 1;
                if (CALL_CDECL(0x59dc50, param_1, 1 - b2, (uint32_t)edi) != 0) {
                    uint32_t b3 = param_1[1] & 1;
                    CALL_CDECL(0x592a90, param_1, 1 - b3, (uint32_t)edi);
                }
            }
            count--;
        } while (count != 0);
        return 1;
    }

    switch (GAME_VAR(uint8_t, 0xa55c8e)) {
    case 0:
        param_1[2] &= 0x1fff;
        if (CALL_CDECL(0x59dca0, param_1) == 0)
            return -1;
        CALL_CDECL(0x5bf800, 0x73);
        CALL_CDECL(0x5bf9a0, 1, 0);
        GAME_VAR(uint8_t, 0xa55c8e) = (uint8_t)(GAME_VAR(uint8_t, 0xa55c8e) + 1);
        return 0;
    case 1:
        if (GAME_VAR(uint32_t, 0xa558b4) == 0)
            return -1;
        if ((GAME_VAR(uint32_t, 0xa54e54) & 0x102) != 0)
            goto dec_state;
        CALL_CDECL(0x5929d0);
        if (CALL_CDECL(0x5aa440, 0xf000f0) == 0)
            return 0;
        {
            uint32_t u8 = GAME_VAR(uint32_t, 0xa55044);
            uint32_t iv = GAME_VAR(uint32_t, 0xa5504c) + GAME_VAR(uint32_t, 0xa55048);
            if (CALL_CDECL(0x59dc50, param_1, u8, iv) == 0)
                return 0;
            if (CALL_CDECL(0x592b00, param_1, u8, iv) == 0)
                return 0;
        }
        if (CALL_CDECL(0x59dca0, param_1) == 1)
            return 1;
        GAME_VAR(uint8_t, 0xa55c8e) = (uint8_t)(GAME_VAR(uint8_t, 0xa55c8e) + 1);
        return 0;
    case 2:
        CALL_CDECL(0x5bf800, 0x75);
        CALL_CDECL(0x5bf9a0, 1, 0);
        GAME_VAR(uint8_t, 0xa55c8e) = (uint8_t)(GAME_VAR(uint8_t, 0xa55c8e) + 1);
        return 0;
    case 3:
        if (GAME_VAR(uint32_t, 0xa558b4) == 0)
            return 1;
        if ((GAME_VAR(uint32_t, 0xa54e54) & 0x102) != 0)
            goto dec_state;
        CALL_CDECL(0x5929d0);
        if (CALL_CDECL(0x5aa440, 0xf000f0) == 0)
            return 0;
        {
            uint32_t u8 = GAME_VAR(uint32_t, 0xa55044);
            uint32_t iv = GAME_VAR(uint32_t, 0xa5504c) + GAME_VAR(uint32_t, 0xa55048);
            uint32_t r = CALL_CDECL(0x583440, param_1, 0);
            if (r == (((iv & 0xff) << 8) | (u8 & 0xff)))
                return 0;
            if (CALL_CDECL(0x59dc50, param_1, u8, iv) == 0)
                return 0;
            if (CALL_CDECL(0x592b00, param_1, u8, iv) == 0)
                return 0;
        }
        return 1;
    default:
        return 0;
    }
dec_state:
    GAME_VAR(uint8_t, 0xa55c8e) = (uint8_t)(GAME_VAR(uint8_t, 0xa55c8e) - 1);
    return 0;
}
