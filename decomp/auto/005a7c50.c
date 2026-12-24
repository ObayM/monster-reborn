#include "../decomp.h"

/* checks/advances a 7-bit state field at 0xa57800 and fires card-triggered message */
GAME_FN(0x5a7c50, CDECLCALL, uint32_t, sub_5a7c50, (uint32_t param_1)) {
    uint32_t t = (uint32_t)((GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3u);
    if ((t >> (param_1 & 31u)) & 1u)
        return 1;

    uint32_t val = GAME_VAR(uint32_t, 0xa57800);
    if ((val & 0x7f00u) <= 0x400u) {
        uint32_t col = (param_1 & 1u) * 0xd44u;
        for (;;) {
            uint32_t esi = (val >> 8) & 0x7fu;
            uint32_t entry = *(const uint32_t *)(uintptr_t)(0xa55d74u + esi * 0x90u + col);
            uint32_t edi = entry & 0xfffu;

            if ((uint16_t)CALL_CDECL(0x4022e0, edi) == 0x243u) {
                if (CALL_CDECL(0x57ec70, param_1, esi, edi) != 0) {
                    uint32_t w = (uint32_t)(*(const uint16_t *)(uintptr_t)(0xa55d74u + esi * 0x90u + col)) & 0xfffu;
                    uint32_t a = CALL_CDECL(0x402290, w);
                    uint8_t *dst = (uint8_t *)guest_frame() + 0x10;
                    CALL_CDECL(0x5bdf40, (uint32_t)(uintptr_t)dst, 0xfau, a);
                    CALL_CDECL(0x5bf800, (uint32_t)(uintptr_t)dst);
                    CALL_CDECL(0x5bf9a0, 1, 0);

                    uint32_t cur = GAME_VAR(uint32_t, 0xa57800);
                    uint16_t x = (uint16_t)((((cur & 0xff00u) + 0x500u) ^ cur) & 0x7f00u);
                    GAME_VAR(uint16_t, 0xa57800) ^= x;
                    return 0;
                }
            }

            {
                uint32_t cur = GAME_VAR(uint32_t, 0xa57800);
                uint16_t x = (uint16_t)((((cur & 0xff00u) + 0x100u) ^ cur) & 0x7f00u);
                GAME_VAR(uint16_t, 0xa57800) ^= x;
            }
            val = GAME_VAR(uint32_t, 0xa57800);
            if ((val & 0x7f00u) > 0x400u)
                return 1;
        }
    } else {
        uint32_t e = ((val >> 8) & 0x7fu) - 5u;
        if (GAME_VAR(uint16_t, 0xa558b4) != 0) {
            uint32_t col = (param_1 & 1u) * 0xd44u;
            uint32_t entry = *(const uint32_t *)(uintptr_t)(0xa55d74u + e * 0x90u + col);
            uint32_t arg2 = ((entry >> 24) & 0x7fu) * 2u + ((entry >> 12) & 1u);
            uint32_t tmp = ((param_1 << 15) | (e & 0x1fu)) | 0x20u;
            uint32_t arg1 = (tmp << 16) | (entry & 0xfffu);
            CALL_CDECL(0x5ba860, arg1, arg2);
            val = GAME_VAR(uint32_t, 0xa57800);
        }
        {
            uint16_t x = (uint16_t)((((val & 0xff00u) - 0x301u) ^ val) & 0x7f00u);
            GAME_VAR(uint16_t, 0xa57800) ^= x;
        }
        {
            uint32_t chk = GAME_VAR(uint32_t, 0xa57800) & 0x7f00u;
            return (chk > 0x400u) ? 1u : 0u;
        }
    }
}
