#include "../decomp.h"

/* scans cyclic 7-bit slot indices until a usable slot is found and activated */
GAME_FN(0x5a6240, CDECLCALL, uint32_t, sub_5a6240, (uint32_t param_1)) {
    uint32_t g = GAME_VAR(uint32_t, 0x00a57800);
    uint32_t side_offset;
    uint32_t slot;
    uint32_t ebx;
    uint32_t edi;
    uint32_t r;
    uint32_t ecx;

    if ((g & 0x7f00) > 0x400)
        return 1;

    side_offset = (param_1 & 1) * 0xd44;

    for (;;) {
        slot = (g >> 8) & 0x7f;
        ebx = slot * 0x90 + side_offset;
        edi = (*(uint32_t *)(0x00a55d74 + ebx)) & 0xfff;

        r = CALL_CDECL(0x569790, param_1, slot, 0x59d);
        if (r != 0 && ((*(uint8_t *)(0x00a55d7a + ebx)) & 1) == 0) {
            CALL_CDECL(0x578390, param_1, edi, slot);
            CALL_CDECL(0x5787f0, param_1, 1000);

            g = GAME_VAR(uint32_t, 0x00a57800);
            ecx = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
            GAME_VAR(uint16_t, 0x00a57800) ^= (uint16_t)ecx;
            return 0;
        }

        g = GAME_VAR(uint32_t, 0x00a57800);
        ecx = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
        GAME_VAR(uint16_t, 0x00a57800) ^= (uint16_t)ecx;

        g = GAME_VAR(uint32_t, 0x00a57800);
        if ((g & 0x7f00) > 0x400)
            return 1;
    }
}
