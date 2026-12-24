#include "../decomp.h"

/* picks a card/zoneslot code with the lowest computed value, skipping param_2, else returns -1 */
GAME_FN(0x5aed60, CDECLCALL, uint32_t, sub_5aed60, (uint32_t param_1, uint32_t param_2, uint32_t param_3))
{
    uint32_t best = 0xffffffffu;
    uint32_t result = CALL_CDECL(0x5ae9c0, param_1, param_2, param_3);
    if (result == 0xffffffffu) {
        const uint16_t *cur = (const uint16_t *)(0xa55d74u + (param_1 & 1u) * 0xd44u);
        for (uint32_t i = 0; i < 5; i++) {
            uint32_t v = (uint32_t)cur[i * 0x48u] & 0xfffu;
            if (v != 0) {
                uint32_t code = ((i & 0xffu) << 8) | (param_1 & 0xffu);
                if (code != param_2) {
                    if (CALL_CDECL(0x5aecb0, param_1, param_1, i, param_3) != 0) {
                        uint32_t out[3];
                        CALL_CDECL(0x56dd30, param_1, i, out);
                        uint32_t edx = out[1];
                        uint32_t eax = out[2];
                        uint32_t cost = eax + edx * 2u;
                        uint32_t id = CALL_CDECL(0x4022e0, v) & 0xffffu;
                        if (id == 0x2dau || id == 0x536u) {
                            cost = 0xfffffffeu;
                        }
                        if (cost < best) {
                            best = cost;
                            result = code;
                        }
                    }
                }
            }
        }
    }
    return result;
}
