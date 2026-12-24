#include "../decomp.h"

/* checks tile flags and a condition value, returning 2 or 0 */
GAME_FN(0x580450, CDECLCALL, uint32_t, sub_580450, (void *param)) {
    uint32_t type = (FIELD(uint16_t, param, 2) >> 6) & 0x3f;
    if (type < 5 || type > 7) {
        return 0;
    }

    uint16_t flags = FIELD(uint16_t, param, 0x10);
    uint32_t idx = (flags >> 9) & 0xf;
    uint32_t side = (flags >> 8) & 1;

    uint32_t off = idx * 0x90 + side * 0xd44;
    uint8_t *base = (uint8_t *)&GAME_VAR(uint8_t, 0x00a55d74);

    if ((FIELD(uint32_t, base, off) & 0xfff) == 0) {
        return 0;
    }
    if ((FIELD(uint8_t, base, off + 6) & 2) == 0) {
        return 0;
    }

    if (CALL_CDECL(0x56c510, side, idx) == 0) {
        return 0;
    }

    uint32_t value = CALL_CDECL(0x56f690, side, idx);
    return ((int32_t)value <= 0x7d0) ? 2u : 0u;
}
