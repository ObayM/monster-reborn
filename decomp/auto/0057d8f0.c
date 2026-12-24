#include "../decomp.h"

/* Resolves a card action using global state and card flags, dispatching handlers */
GAME_FN(0x57d8f0, CDECLCALL, uint32_t, sub_57d8f0_57d8f0, (uint16_t *card)) {
    uint32_t state = (uint32_t)GAME_VAR(uint16_t, 0xa55c8c) >> 8;

    if (state == 0) {
        uint32_t flags = ((uint32_t)GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3;
        uint32_t sel = ((uint32_t)((volatile uint8_t *)card)[2]) & 1;

        if ((flags >> (sel & 31)) & 1) {
            uint32_t outer;
            for (outer = 0; outer < 2; outer++) {
                uint32_t p2 = (((uint32_t)((volatile uint8_t *)card)[2]) & 1) ^
                              (outer == 0 ? 1u : 0u);
                uint32_t p3;
                for (p3 = 0; p3 <= 4; p3++) {
                    if (CALL_CDECL(0x59dc50, card, p2, p3) != 0) {
                        CALL_CDECL(0x577b30, p2, p3);
                        return 1;
                    }
                }
            }
            return 1;
        }

        {
            uint8_t buf[0x200] = {0};
            uint32_t v = CALL_CDECL(0x402460, 0x39);
            v = CALL_CDECL(0x402290, v);
            CALL_CDECL(0x5bdf40, buf, 0x13, v);
            CALL_CDECL(0x5bf800, buf);
            {
                uint16_t old = GAME_VAR(uint16_t, 0xa55c8c);
                uint32_t next = ((old & 0xff00u) + 0x100u) ^ (old & 0xffu);
                GAME_VAR(uint16_t, 0xa55c8c) = (uint16_t)next;
            }
        }
        return 0;
    } else if (state == 1) {
        if (CALL_CDECL(0x5aa440, 0xe000e0) != 0) {
            uint32_t esi = GAME_VAR(uint32_t, 0xa55044);
            uint32_t edi = GAME_VAR(uint32_t, 0xa5504c) + GAME_VAR(uint32_t, 0xa55048);
            if (CALL_CDECL(0x59dc50, card, esi, edi) != 0) {
                if (CALL_CDECL(0x5aa480) != 0) {
                    CALL_CDECL(0x577b30, esi, edi);
                    return 1;
                }
            }
        }
        return 0;
    }
    return 0;
}
