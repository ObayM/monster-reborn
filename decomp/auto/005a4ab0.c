#include "../decomp.h"

/* validates a rotating candidate slot and, on success, commits a constructed card value */
GAME_FN(0x5A4AB0, CDECLCALL, uint32_t, sub_5a4ab0, (uint32_t param_1)) {
    uint32_t g = GAME_VAR(uint32_t, 0x00A57800);
    if ((g & 0x7F00u) >= 0xA00u) {
        return 1;
    }

    uint32_t p = param_1;

    for (;;) {
        uint32_t c = (g >> 8) & 0x7Fu;
        uint32_t q = c / 5u;
        uint32_t r = c % 5u;
        uint32_t x = q ^ p;
        uint32_t bit = x & 1u;
        uint32_t candidate =
            *(uint32_t *)((uint8_t *)0x00A55D74u + r * 0x90u + bit * 0xD44u) & 0xFFFu;

        uint32_t ok = 0;
        if (CALL_CDECL(0x569790u, x, r, 0x2F9u) != 0u) {
            if (CALL_CDECL(0x56DB30u, x, r, 0x2F9u) != 0u) {
                uint32_t t = CALL_CDECL(0x56A030u, x);
                if (!((int32_t)t < 0)) {
                    if (CALL_CDECL(0x570B40u, x) != 0u) {
                        ok = 1;
                    }
                }
            }
        }

        if (ok) {
            uint32_t card_id = CALL_CDECL(0x402460u, 0x780u);
            uint32_t slotval = (card_id & 0xFFFu) | ((x & 1u) << 12);
            /* the original reuses its incoming argument slot as the buffer passed below */
            uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0x14);
            *slot = slotval;

            CALL_CDECL(0x578390u, x, candidate, r);
            CALL_CDECL(0x5ADA20u, x, slot, 1u, 0u, 1u, 0u, 0u);
            CALL_CDECL(0x574900u, x, r, 0x2F9u, 0u);
            return 0;
        }

        uint32_t gg = GAME_VAR(uint32_t, 0x00A57800);
        uint32_t mask = ((((gg & 0xFF00u) + 0x100u) ^ gg) & 0x7F00u);
        GAME_VAR(uint16_t, 0x00A57800) = (uint16_t)((uint16_t)gg ^ (uint16_t)mask);

        g = GAME_VAR(uint32_t, 0x00A57800);
        if ((g & 0x7F00u) >= 0xA00u) {
            return 1;
        }
    }
}
