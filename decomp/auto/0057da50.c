#include "../decomp.h"

/* advances a global phase counter and dispatches per phase */
GAME_FN(0x57da50, CDECLCALL, uint32_t, sub_57da50_57da50, (uint32_t param_1, uint32_t param_2)) {
    uint32_t sel = ((uint32_t)GAME_VAR(volatile uint16_t, 0xa55c8c) >> 8) & 0xffu;

    if (sel == 0) {
        if ((FIELD(volatile uint16_t, (void *)param_1, 2) & 0x3000u) == 0x1000u) {
            GAME_VAR(volatile uint16_t, 0xa558b4) = 1;
        } else {
            uint32_t r = CALL_CDECL(0x5826d0, param_1, param_2, 0);
            if (r == 2 &&
                (((((((uint32_t)GAME_VAR(volatile uint8_t, 0xa54e5c)) >> 1) & 3u) >>
                   (FIELD(volatile uint8_t, (void *)param_1, 2) & 1u)) & 1u) == 0)) {
                CALL_CDECL(0x5bf800, 0x10e);
                CALL_CDECL(0x5bf9a0, 1, 0);
            } else {
                GAME_VAR(volatile uint16_t, 0xa558b4) = 0;
            }
        }
        {
            uint32_t cur = GAME_VAR(volatile uint16_t, 0xa55c8c);
            uint32_t nxt = ((cur & 0xff00u) + 0x100u) ^ (cur & 0xffu);
            GAME_VAR(volatile uint16_t, 0xa55c8c) = (uint16_t)nxt;
        }
        return 0;
    }

    if (sel == 1) {
        uint16_t v = GAME_VAR(volatile uint16_t, 0xa558b4);
        FIELD(volatile uint16_t, (void *)param_1, 6) = v;
        if (GAME_VAR(volatile uint16_t, 0xa558b4) == 0)
            return 1;
        CALL_CDECL(0x5bf800, 0x14);
        {
            uint32_t cur = GAME_VAR(volatile uint16_t, 0xa55c8c);
            uint32_t nxt = ((cur & 0xff00u) + 0x100u) ^ (cur & 0xffu);
            GAME_VAR(volatile uint16_t, 0xa55c8c) = (uint16_t)nxt;
        }
        return 0;
    }

    if (sel == 2) {
        CALL_CDECL(0x5929d0);
        if (CALL_CDECL(0x5aa440, 1) != 0) {
            uint32_t esi = GAME_VAR(volatile uint32_t, 0xa55044);
            uint32_t edi = GAME_VAR(volatile uint32_t, 0xa5504c);
            uint32_t bit = esi & 1u;
            uint32_t idx = edi + 849u * bit;
            uint16_t raw = FIELD(volatile uint16_t, (void *)0xa56434u, 4u * idx);
            uint32_t b = CALL_CDECL(0x4025d0, ((uint32_t)raw) & 0xfffu);
            if ((uint16_t)b == 0x16 && CALL_CDECL(0x5aa480) != 0) {
                CALL_CDECL(0x575a10, esi, edi);
                return 1;
            }
        }
        if ((GAME_VAR(volatile uint32_t, 0xa54e54) & 0x102u) != 0) {
            uint32_t cur = GAME_VAR(volatile uint16_t, 0xa55c8c);
            uint32_t ecx = (~cur) & 0xffu;
            uint32_t edx = (cur & 0xff00u) - 1u;
            GAME_VAR(volatile uint16_t, 0xa55c8c) = (uint16_t)(ecx ^ edx);
        }
        return 0;
    }

    return 0;
}
