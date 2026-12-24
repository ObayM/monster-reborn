#include "../decomp.h"

/* Derives a 7-bit key from the low word of 0xa57800, looks it up, and on a hit refreshes matching entries in two per-parity tables */
GAME_FN(0x5a4c60, CDECLCALL, uint32_t, sub_5a4c60, (uint32_t param)) {
    uint32_t g = GAME_VAR(uint32_t, 0xa57800);
    if ((g & 0x7f00) >= 0x200)
        return 1;
    for (;;) {
        uint32_t key = ((g >> 8) & 0x7f) ^ param;
        if (CALL_CDECL(0x5709d0, key, 0x443) == 0) {
            uint32_t v = GAME_VAR(uint32_t, 0xa57800);
            uint32_t d = (((v & 0xff00u) + 0x100u) ^ v) & 0x7f00u;
            GAME_VAR(uint32_t, 0xa57800) = (v & 0xffff0000u) | ((v ^ d) & 0xffffu);
            g = GAME_VAR(uint32_t, 0xa57800);
            if ((g & 0x7f00) >= 0x200)
                return 1;
            continue;
        }

        uint32_t a = key & 1;
        uint32_t base = a * 0xd44u;

        int32_t cnt = (int32_t)*(uint8_t *)(0xa55d68u + base) - 1;
        if (cnt >= 0) {
            uint8_t *p = (uint8_t *)(0xa56434u + base) + (uint32_t)cnt * 4;
            do {
                uint32_t val = *(uint32_t *)p;
                uint32_t arg2 = ((val >> 12) & 1) + ((val >> 24) & 0x7f) * 2;
                if (CALL_CDECL(0x570c70, key, arg2) != 0) {
                    uint32_t id = CALL_CDECL(0x402460, 0x443);
                    CALL_CDECL(0x578400, key, id);
                    CALL_CDECL(0x575970, key, (uint32_t)cnt, 0);
                }
                cnt--;
                p -= 4;
            } while (cnt >= 0);
        }

        {
            uint8_t *p = (uint8_t *)(0xa56044u + base);
            int32_t idx = 5;
            do {
                uint32_t val = *(uint32_t *)p;
                if ((val & 0xfff) != 0 && (p[6] & 2) == 0) {
                    uint32_t arg2 = ((val >> 12) & 1) + ((val >> 24) & 0x7f) * 2;
                    if (CALL_CDECL(0x570c70, key, arg2) != 0) {
                        uint32_t id1 = CALL_CDECL(0x402460, 0x443);
                        CALL_CDECL(0x578400, key, id1);
                        uint32_t id2 = CALL_CDECL(0x402460, 0x443) & 0xffff;
                        CALL_CDECL(0x577bf0, key, (uint32_t)idx, 0, id2);
                    }
                }
                idx++;
                p += 0x90;
            } while (idx <= 10);
        }

        {
            uint32_t v = GAME_VAR(uint32_t, 0xa57800);
            uint32_t d = (((v & 0xff00u) + 0x100u) ^ v) & 0x7f00u;
            GAME_VAR(uint32_t, 0xa57800) = (v & 0xffff0000u) | ((v ^ d) & 0xffffu);
        }
        return 0;
    }
}
