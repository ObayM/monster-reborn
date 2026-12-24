#include "../decomp.h"

/* Probes a slot derived from global state, updates that state, and returns 0 on success or 1 when exhausted. */
GAME_FN(0x5A6AB0, CDECLCALL, uint32_t, sub_5a6ab0, (uint32_t param_1)) {
    if ((GAME_VAR(uint16_t, 0x00A57800) & 0x7f00u) >= 0x500u) {
        return 1;
    }

    for (;;) {
        uint32_t side = 1u - param_1;
        uint32_t g = GAME_VAR(uint16_t, 0x00A57800);
        uint32_t slot = ((g >> 8) & 0x7fu) + 5u;
        uint32_t value = *(uint32_t *)(0x00A55D74u
                                       + slot * 0x90u
                                       + (side & 1u) * 0xD44u) & 0xfffu;

        if (CALL_CDECL(0x569790, side, slot, 0x42cu) != 0) {
            CALL_CDECL(0x578390, side, value, slot);
            CALL_CDECL(0x5787F0, 1u - side, 1000u);

            g = GAME_VAR(uint16_t, 0x00A57800);
            uint32_t mask = (((g & 0xff00u) + 0x100u) ^ g) & 0x7f00u;
            GAME_VAR(uint16_t, 0x00A57800) = (uint16_t)(g ^ mask);
            return 0;
        }

        g = GAME_VAR(uint16_t, 0x00A57800);
        uint32_t mask = (((g & 0xff00u) + 0x100u) ^ g) & 0x7f00u;
        GAME_VAR(uint16_t, 0x00A57800) = (uint16_t)(g ^ mask);

        if ((GAME_VAR(uint16_t, 0x00A57800) & 0x7f00u) >= 0x500u) {
            return 1;
        }
    }
}
