#include "../decomp.h"

/* rolls a pseudo-random table entry based on the global at 0xa57800; returns 0 on success, 1 otherwise */
GAME_FN(0x5a6bb0, CDECLCALL, uint32_t, sub_5a6bb0, (uint32_t param_1)) {
    uint32_t ebx, ebp, slot, edi, g, mask;
    g = GAME_VAR(uint32_t, 0xa57800);
    if ((g & 0x7f00) >= 0x500)
        return 1;
    ebx = 1 - param_1;
    ebp = (ebx & 1) * 0xd44;
    for (;;) {
        g = GAME_VAR(uint32_t, 0xa57800);
        slot = ((g >> 8) & 0x7f) + 5;
        edi = *(uint32_t *)((uint8_t *)0xa55d74 + slot * 0x90 + ebp) & 0xfff;
        if (CALL_CDECL(0x569790, ebx, slot, 0x445) != 0) {
            if (CALL_CDECL(0x56d240, 1 - ebx) != 0xffffffffU) {
                CALL_CDECL(0x578390, ebx, edi, slot);
                CALL_CDECL(0x5787f0, 1 - ebx, 1000);
                g = GAME_VAR(uint32_t, 0xa57800);
                mask = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
                GAME_VAR(uint16_t, 0xa57800) ^= (uint16_t)mask;
                return 0;
            }
        }
        g = GAME_VAR(uint32_t, 0xa57800);
        mask = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
        GAME_VAR(uint16_t, 0xa57800) ^= (uint16_t)mask;
        if ((GAME_VAR(uint32_t, 0xa57800) & 0x7f00) >= 0x500)
            return 1;
    }
}
