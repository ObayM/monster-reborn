#include "../decomp.h"

/* build a small 20-byte descriptor and pass it to Effect_CanUseFaceUp */
GAME_FN(0x57ec70, CDECLCALL, uint32_t, sub_57ec70, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint16_t local[10] = {0};
    uint32_t a;
    uint32_t idx;
    uint32_t v;
    uint32_t field;
    uint32_t bit;
    uint32_t edx;
    uint32_t ebx;

    local[0] = (uint16_t)param_3;

    a = param_1 & 1u;
    local[1] = (uint16_t)(((param_1 & 1u) | ((param_2 & 0x1fu) << 1)) & 0xf03fu);

    ebx = (uint32_t)local[2];

    idx = param_2 * 0x24u + a * 0x351u;
    v = *(uint32_t *)(Place_Card + idx * 4u);

    field = (v >> 24) & 0x7fu;
    bit = (v >> 12) & 1u;

    edx = bit + field * 2u;
    edx <<= 5;
    edx ^= ebx;
    edx &= 0x1fe0u;

    local[2] ^= (uint16_t)edx;

    return CALL(Effect_CanUseFaceUp, (uint16_t *)local, 0);
}
