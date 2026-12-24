#include "../decomp.h"

/* checks whether the entry at p is valid and its card is currently selected */
GAME_FN(0x5816e0, CDECLCALL, uint32_t, sub_5816e0_5816e0, (uint8_t *p)) {
    uint32_t t;
    uint32_t id;
    uint32_t r;
    uint32_t sel;

    t = *(uint8_t *)(p + 2) & 1;
    if (CALL_CDECL(0x570b40, t) == 0) return 0;

    t = *(uint8_t *)(p + 2) & 1;
    if (CALL_CDECL(0x56a000, t) == 0) return 0;

    id = (uint32_t)*(uint16_t *)p;
    r = CALL_CDECL(0x4022e0, id, 0);

    t = *(uint8_t *)(p + 2) & 1;
    sel = CALL_CDECL(0x599e30, t, r, 0);
    return (int32_t)sel > 0 ? 1u : 0u;
}
