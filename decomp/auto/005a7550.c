#include "../decomp.h"

/* Polls the active event slot, notifies it, or scans for event 0x489 and marks it handled */
GAME_FN(0x5a7550, CDECLCALL, uint32_t, sub_5a7550, (uint32_t param_1)) {
    uint32_t v = 1u - param_1;
    uint32_t g = GAME_VAR(uint32_t, 0xa57800);
    uint32_t idx = (g >> 8) & 0x7fu;

    if (idx != 0) {
        uint32_t entry_index;
        uint32_t entry;
        uint32_t low;
        uint32_t event_arg;
        uint32_t arg1;
        uint32_t arg2;

        if (GAME_VAR(uint16_t, 0xa57822) == 0)
            return 1;

        entry_index = idx * 0x24u + (v & 1u) * 0x351u;
        entry = GAME_VAR(uint32_t, 0xa55d74u + entry_index * 4u);
        low = entry & 0xfffu;

        event_arg = ((v != 0) ? 0x8000u : 0u) | 0x91u;
        CALL_CDECL(0x5b9170, event_arg, idx, 0u, 0u);

        entry = GAME_VAR(uint32_t, 0xa55d74u + entry_index * 4u);
        arg1 = ((((idx & 0x1fu) | (v << 15) | 0x20u) << 16) | (low & 0xffffu));
        arg2 = ((entry >> 12) & 1u) + (((entry >> 24) & 0x7fu) * 2u);

        CALL_CDECL(0x5ba860, arg1, arg2);
        GAME_VAR(uint16_t, 0xa57800) =
            (uint16_t)(GAME_VAR(uint16_t, 0xa57800) & 0x80ffu);
        return 0;
    }

    GAME_VAR(uint16_t, 0xa57800) = (uint16_t)((g & 0x85ffu) | 0x0500u);

    for (;;) {
        uint32_t curg = GAME_VAR(uint32_t, 0xa57800);
        uint32_t cur_idx;
        uint32_t entry_index;
        uint32_t entry;
        uint32_t low;
        uint32_t card_id;
        uint32_t old;
        uint32_t delta;

        if ((curg & 0x7f00u) >= 0xa00u)
            return 1;

        cur_idx = (curg >> 8) & 0x7fu;
        entry_index = cur_idx * 0x24u + (v & 1u) * 0x351u;
        entry = GAME_VAR(uint32_t, 0xa55d74u + entry_index * 4u);
        low = entry & 0xfffu;

        card_id = CALL_CDECL(0x4022e0, low);
        if ((uint16_t)card_id == 0x0489u) {
            if (CALL_CDECL(0x57ec70, v, cur_idx, low) != 0) {
                CALL_CDECL(0x5bcf40, v, 0x0489u);
                return 0;
            }
        }

        old = GAME_VAR(uint32_t, 0xa57800);
        delta = (old & 0xff00u) + 0x100u;
        delta ^= old;
        delta &= 0x7f00u;
        GAME_VAR(uint16_t, 0xa57800) =
            (uint16_t)(GAME_VAR(uint16_t, 0xa57800) ^ (uint16_t)delta);
    }
}
