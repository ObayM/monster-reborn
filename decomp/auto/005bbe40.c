#include "../decomp.h"

/* consumes pending 20-byte entries from a queue at 0xa558c0, copying up to 16 into a second buffer and shifting the rest down */
GAME_FN(0x5bbe40, CDECLCALL, uint32_t, sub_5bbe40, (void)) {
    if (GAME_VAR(uint16_t, 0xa55c86) & 1) {
        return CALL_CDECL(AT_sub_5bafd0);
    }
    if (GAME_VAR(uint8_t, 0xa55c88) & 1) {
        return CALL_CDECL(AT_StateUpdate_5bb720);
    }
    if (GAME_VAR(uint16_t, 0xa55c84) == 0) {
        if (GAME_VAR(uint32_t, 0xa55ce8) & 0x2000) {
            if (CALL(StateMachine_Step_597e90) != 0) {
                GAME_VAR(uint16_t, 0xa55ce8) &= 0xdfff;
            }
            return 1;
        }
        return 0;
    }
    int32_t esi = 0;
    uint32_t edi = 0xa55b40;
    GAME_VAR(uint16_t, 0xa55c80) = 0;
    do {
        CALL(MemCopy_5bde10, edi, edi - 0x280, 0x14);
        uint16_t c = (uint16_t)(GAME_VAR(uint16_t, 0xa55c80) + 1);
        GAME_VAR(uint16_t, 0xa55c80) = c;
        if (c >= 0x10) break;
        esi++;
        edi += 0x14;
    } while (esi < (int32_t)GAME_VAR(uint16_t, 0xa55c84));

    int32_t n = (int32_t)GAME_VAR(uint16_t, 0xa55c84);
    if (esi < n && (n - esi) > 0) {
        int32_t ebx = 0;
        uint32_t src = 0xa558c0 + (uint32_t)esi * 0x14;
        uint32_t dst = 0xa558c0;
        int32_t lim;
        do {
            CALL(MemCopy_5bde10, dst, src, 0x14);
            lim = (int32_t)GAME_VAR(uint16_t, 0xa55c84) - esi;
            ebx++;
            src += 0x14;
            dst += 0x14;
        } while (ebx < lim);
    }
    GAME_VAR(uint16_t, 0xa55c84) = (uint16_t)(GAME_VAR(uint16_t, 0xa55c84) - (uint16_t)esi);
    GAME_VAR(uint16_t, 0xa55c86) = (GAME_VAR(uint16_t, 0xa55c80) != 0) ? 1 : 0;
    return 1;
}
