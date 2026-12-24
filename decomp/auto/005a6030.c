#include "../decomp.h"

/* tries to select a slot and configure/play it; returns 0 on success, 1 if no free slot */
GAME_FN(0x5a6030, CDECLCALL, uint32_t, sub_5a6030, (uint32_t param)) {
    uint32_t g;
    uint32_t slot;
    uint32_t value;
    uint32_t mask;
    uint32_t slot_base;

    g = GAME_VAR(uint32_t, 0xa57800);
    if ((g & 0x7f00u) > 0x400u)
        return 1;

    slot_base = (param & 1u) * 0xd44u;

    for (;;) {
        g = GAME_VAR(uint32_t, 0xa57800);
        slot = (g >> 8) & 0x7fu;

        value = FIELD(uint32_t, (void *)0xa55d74, slot_base + slot * 0x90u) & 0xfffu;

        if (CALL_CDECL(0x569790u, param, slot, 0x228u) != 0) {
            CALL_CDECL(0x578390u, param, value, slot);
            CALL_CDECL(0x5784e0u, param, 0x12cu);

            g = GAME_VAR(uint32_t, 0xa57800);
            mask = ((g & 0xff00u) + 0x100u) ^ g;
            mask &= 0x7f00u;
            GAME_VAR(uint32_t, 0xa57800) ^= mask;
            return 0;
        }

        g = GAME_VAR(uint32_t, 0xa57800);
        mask = ((g & 0xff00u) + 0x100u) ^ g;
        mask &= 0x7f00u;
        GAME_VAR(uint32_t, 0xa57800) ^= mask;

        g = GAME_VAR(uint32_t, 0xa57800);
        if ((g & 0x7f00u) > 0x400u)
            return 1;
    }
}
