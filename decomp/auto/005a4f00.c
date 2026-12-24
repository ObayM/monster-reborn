#include "../decomp.h"

/* Advances the 7-bit ring cursor in the word at 0xa57800 over 6-byte records at 0x5efa44;
   validates the current entry and raises the error flag / dialog on failure. */
GAME_FN(0x5a4f00, CDECLCALL, uint32_t, sub_5a4f00, (uint32_t param_1))
{
    uint8_t buf[256] = {0};
    uint32_t dat = GAME_VAR(uint32_t, 0x5efa64);
    uint32_t idx = ((uint32_t)GAME_VAR(uint16_t, 0xa57800) >> 8) & 0x7f;

    if ((int32_t)idx >= (int32_t)dat) {
        uint32_t rel = idx - dat;
        uint32_t elem = *(uint16_t *)(uintptr_t)(0x5efa44u + rel * 6u);
        if (GAME_VAR(uint16_t, 0xa558b4) != 0) {
            uint32_t id = CALL_CDECL(0x402460, elem) & 0xffff;
            uint32_t v = id | (param_1 << 31) | 0x085f0000;
            CALL_CDECL(0x5ba490, v, 0, 0);
        } else {
            CALL_CDECL(0x5797c0, param_1, elem, 0);
            uint32_t w = GAME_VAR(uint16_t, 0xa57800);
            uint32_t t = (((w & 0xff00) + 0x100) ^ w) & 0x7f00;
            GAME_VAR(uint16_t, 0xa57800) = (uint16_t)(w ^ t);
        }
        {
            uint32_t dat2 = GAME_VAR(uint32_t, 0x5efa64);
            uint32_t w = GAME_VAR(uint16_t, 0xa57800);
            uint32_t t = (((w & 0xff00) - (dat2 << 8)) ^ w) & 0x7f00;
            GAME_VAR(uint16_t, 0xa57800) = (uint16_t)(w ^ t);
            uint32_t newidx = ((uint32_t)GAME_VAR(uint16_t, 0xa57800) >> 8) & 0x7f;
            return (uint32_t)((int32_t)newidx >= (int32_t)dat2);
        }
    }

    for (;;) {
        uint32_t elem = *(uint16_t *)(uintptr_t)(0x5efa44u + idx * 6u);
        uint32_t id = CALL_CDECL(0x402460, elem) & 0xffff;
        uint32_t v = id | (param_1 << 31) | 0x085f0000;
        uint32_t r = CALL_CDECL(0x57ee80, v, 0, 0);
        if (r != 0) {
            uint8_t b = GAME_VAR(uint8_t, 0xa54e5c);
            uint32_t s = ((((uint32_t)b >> 1) & 3u) >> (param_1 & 0x1fu)) & 1u;
            if (s != 0 || *(uint16_t *)(uintptr_t)(0x5efa48u + idx * 6u) == 0) {
                GAME_VAR(uint16_t, 0xa558b4) = 1;
            } else {
                uint32_t a = CALL_CDECL(0x402290, id);
                CALL_CDECL(0x5bdf40, (uint32_t)(uintptr_t)buf, 0xfa, a);
                CALL_CDECL(0x5bf800, (uint32_t)(uintptr_t)buf);
                CALL_CDECL(0x5bf9a0, 1, 0);
            }
            uint32_t w = GAME_VAR(uint16_t, 0xa57800);
            uint32_t dat2 = GAME_VAR(uint32_t, 0x5efa64);
            uint32_t t = (((dat2 << 8) + (w & 0xff00)) ^ w) & 0x7f00;
            GAME_VAR(uint16_t, 0xa57800) = (uint16_t)(w ^ t);
            return 0;
        }
        {
            uint32_t w = GAME_VAR(uint16_t, 0xa57800);
            uint32_t t = (((w & 0xff00) + 0x100) ^ w) & 0x7f00;
            GAME_VAR(uint16_t, 0xa57800) = (uint16_t)(w ^ t);
        }
        dat = GAME_VAR(uint32_t, 0x5efa64);
        idx = ((uint32_t)GAME_VAR(uint16_t, 0xa57800) >> 8) & 0x7f;
        if ((int32_t)idx >= (int32_t)dat)
            return 1;
    }
}
