#include "../decomp.h"

/* scans side/slot table entries, advances a rotating global index, and applies the effect for a matching entry */
GAME_FN(0x5a6f90, CDECLCALL, uint32_t, sub_5a6f90, (uint32_t param_1)) {
    uint32_t g = GAME_VAR(uint32_t, 0xa57800);
    if ((g & 0x7f00u) >= 0x500u) return 1u;

    uint32_t side = 1u - param_1;
    uint32_t off = (side & 1u) * 0xd44u;

    for (;;) {
        uint32_t slot = ((g >> 8) & 0x7fu) + 5u;
        uint32_t table_value = FIELD(uint32_t, (void *)0xa55d74u, slot * 0x90u + off) & 0xfffu;

        if (CALL_CDECL(0x569790, side, slot, 0x492u) != 0u) {
            uint32_t value = CALL_CDECL(0x56fb40, side, slot) & 0xffffu;
            uint32_t low = value & 0xffu;
            uint32_t high = (value >> 8) & 0xffu;

            if (value != 0xffffu) {
                uint32_t found = CALL_CDECL(0x56dc10, low, high, side, slot);
                uint32_t idx = found + high * 0x48u + (low & 1u) * 0x6a2u;
                uint8_t flag = FIELD(uint8_t, (void *)0xa55dc0u, idx * 2u);

                if ((flag & 0xfu) == 1u) {
                    CALL_CDECL(0x578390, side, table_value, slot);
                    uint32_t a = CALL_CDECL(0x56f690, low, high);
                    uint32_t b = CALL_CDECL(0x5be050, a);
                    CALL_CDECL(0x5787f0, side, b);

                    uint32_t old = GAME_VAR(uint32_t, 0xa57800);
                    uint32_t toggle = (((old & 0xff00u) + 0x100u) ^ old) & 0x7f00u;
                    GAME_VAR(uint16_t, 0xa57800) ^= (uint16_t)toggle;
                    return 0u;
                }
            }
        }

        uint32_t old = GAME_VAR(uint32_t, 0xa57800);
        uint32_t toggle = (((old & 0xff00u) + 0x100u) ^ old) & 0x7f00u;
        GAME_VAR(uint16_t, 0xa57800) ^= (uint16_t)toggle;

        g = GAME_VAR(uint32_t, 0xa57800);
        if ((g & 0x7f00u) >= 0x500u) return 1u;
    }
}
