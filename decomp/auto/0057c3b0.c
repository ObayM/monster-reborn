#include "../decomp.h"

/* validates a side/index entry in a table and checks two unit-type predicates */
GAME_FN(0x57c3b0, CDECLCALL, uint32_t, sub_57c3b0, (uint32_t param_1, uint32_t param_2)) {
    uint32_t side = param_2 & 1u;
    uint32_t idx = (param_2 >> 8) & 0xffu;
    uint32_t low = param_2 & 0xffu;
    uint32_t off = idx * 0x90u + side * 0xd44u;
    uint32_t code = *(uint16_t *)(0x00a55d74u + off) & 0xfffu;

    (void)param_1;

    if ((int32_t)idx >= 5) {
        return 0;
    }
    if (code == 0) {
        return 0;
    }
    if ((*(uint8_t *)(0x00a55d7au + off) & 2u) == 0) {
        return 0;
    }
    if (CALL_CDECL(0x56c510, low, idx) == 0) {
        return 0;
    }
    if ((uint16_t)CALL_CDECL(0x4025d0, code) >= 0x15u) {
        return 0;
    }
    return ((uint16_t)CALL_CDECL(0x402740, code) == 2u) ? 1u : 0u;
}
