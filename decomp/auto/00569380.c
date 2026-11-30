#include "../decomp.h"

/* builds per-player card slot tables (two lists) from the deck arrays, tagging entries with player bit and sequence numbers */
GAME_FN(0x569380, CDECLCALL, void, sub_569380_569380, (uint32_t p)) {
    uint32_t flag = (p == ((~GAME_VAR(uint8_t, 0xa54e5c)) & 1u)) ? 1u : 0u;
    uint32_t ebx = p * 0xd44u;
    uint32_t counter = 1;
    uint32_t pm, esi, edi, i;
    uint32_t src, dst;

    CALL_CDECL(0x5bddf0, 0xa56574u + ebx, 0x140);
    pm = p & 1u;
    esi = pm * 0xd44u;
    edi = flag * 0xe2u;
    GAME_VAR(uint16_t, 0xa55d68u + esi) = (uint16_t)(GAME_VAR(uint16_t, 0xa55d68u + esi) & 0xff);

    if (GAME_VAR(uint16_t, 0xa54f3cu + edi) != 0) {
        src = 0xa54e60u + edi;
        dst = 0xa56574u + esi;
        i = 0;
        do {
            uint32_t v = (GAME_VAR(uint16_t, src) & 0xfffu) | (GAME_VAR(uint32_t, dst) & 0xffffe000u) | (pm << 12);
            GAME_VAR(uint32_t, dst) = v;
            if ((int32_t)CALL_CDECL(0x44baa0) > 1000) {
                uint32_t n = ((counter & 0x7fu) << 24) | (GAME_VAR(uint32_t, dst) & 0x80ffffffu);
                counter++;
                GAME_VAR(uint32_t, dst) = n;
            }
            src += 2;
            {
                uint32_t w = GAME_VAR(uint16_t, 0xa55d68u + esi);
                GAME_VAR(uint16_t, 0xa55d68u + esi) = (uint16_t)((((w & 0xff00u) + 0x100u) ^ (w & 0xffu)));
            }
            i++;
            dst += 4;
        } while ((int32_t)i < (int32_t)GAME_VAR(uint16_t, 0xa54f3cu + edi));
    }

    GAME_VAR(uint16_t, 0xa55d6au + esi) = (uint16_t)(GAME_VAR(uint16_t, 0xa55d6au + esi) & 0xff);

    if (GAME_VAR(uint16_t, 0xa54f40u + edi) != 0) {
        src = 0xa54f1eu + edi;
        dst = 0xa566b4u + esi;
        i = 0;
        do {
            uint32_t v = (GAME_VAR(uint16_t, src) & 0xfffu) | (GAME_VAR(uint32_t, dst) & 0xffffe000u) | (pm << 12);
            GAME_VAR(uint32_t, dst) = v;
            if ((int32_t)CALL_CDECL(0x44baa0) > 1000) {
                uint32_t n = ((counter & 0x7fu) << 24) | (GAME_VAR(uint32_t, dst) & 0x80ffffffu);
                counter++;
                GAME_VAR(uint32_t, dst) = n;
            }
            src += 2;
            {
                uint32_t w = GAME_VAR(uint16_t, 0xa55d6au + esi);
                uint32_t nw = ((w & 0xff00u) + 0x100u) ^ (w & 0xffu);
                i++;
                dst += 4;
                GAME_VAR(uint16_t, 0xa55d6au + esi) = (uint16_t)nw;
            }
        } while ((int32_t)i < (int32_t)GAME_VAR(uint16_t, 0xa54f40u + edi));
    }

    GAME_VAR(uint16_t, 0xa55d66u + ebx) = (uint16_t)counter;
}
