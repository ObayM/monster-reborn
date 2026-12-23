#include "../decomp.h"

/* looks up a location key and maps its 24-bit value through a lookup table */
GAME_FN(0x568b90, CDECLCALL, uint32_t, Card_GetMappedValue_568b90, (uint32_t key)) {
    uint32_t v = CALL_CDECL(0x5687d0, key);
    if (v == 0x1000) {
        return 0;
    }
    return CALL_CDECL(0x570230, v & 0xff, (v >> 8) & 0xff, (int32_t)(v >> 16)) & 0xffff;
}
