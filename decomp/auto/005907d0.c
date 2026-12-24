#include "../decomp.h"

/* checks an object's flag, looks up a cell, and triggers its update if active */
GAME_FN(0x5907d0, CDECLCALL, uint16_t, sub_5907d0, (uint8_t *base)) {
    if ((*(uint8_t *)(base + 4) & 4) != 0)
        return 0;

    if (CALL_CDECL(0x583470, base, 0, 0) == 0)
        return 0;

    uint32_t v = CALL_CDECL(0x583440, base, 0);
    uint32_t side = v & 0xff;
    uint32_t slot = (v >> 8) & 0xff;
    uint32_t offset = slot * 0x90 + (v & 1) * 0xd44;

    if ((*(uint32_t *)(0x00a55d74u + offset) & 0xfff) == 0)
        return 0;
    if ((*(uint8_t *)(0x00a55d7au + offset) & 2) == 0)
        return 0;

    CALL_CDECL(0x579990, side, slot, 0x11, 1);
    CALL_CDECL(0x5751e0, base, side, slot, 0, 0);
    return 0;
}
