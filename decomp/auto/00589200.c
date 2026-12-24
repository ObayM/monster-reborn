#include "../decomp.h"

/* validates a cell slot, updates it and posts the corresponding card/move events */
GAME_FN(0x589200, CDECLCALL, uint16_t, sub_589200, (uint8_t *p)) {
    uint32_t out = 0;
    uint32_t v, lo, hi, card, w, u;

    if ((FIELD(uint8_t, p, 4) & 4u) != 0) return 0;
    if (CALL_CDECL(0x583470, p, 0u, &out) == 0) return 0;

    v = out;
    lo = v & 0xffu;
    hi = (v >> 8) & 0xffu;

    if (lo == (uint32_t)(FIELD(uint8_t, p, 2) & 1u)) return 0;
    if ((*(const uint32_t *)(0xa55d74u + hi * 0x90u + (lo & 1u) * 0xd44u) & 0xfffu) == 0) return 0;
    if (CALL_CDECL(0x583510, p, lo, hi) == 0) return 0;

    card = CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, p, 0)) & 0xffffu;
    CALL_CDECL(0x574900, lo, hi, card, 1u);

    u = ((uint32_t)(FIELD(uint8_t, p, 2) & 1u) << 8) | 3u;
    w = (uint32_t)FIELD(uint16_t, p, 0);
    CALL_CDECL(0x5747e0, lo, w, v & 0xffffu, u);

    return 0;
}
