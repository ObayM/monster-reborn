#include "../decomp.h"

/* probes flags and invokes the matching handler; preserves only the high half of the handler result */
GAME_FN(0x585350, CDECLCALL, uint32_t, sub_585350, (uint32_t object))
{
    uint8_t *slot = (uint8_t *)guest_frame() + 8;
    uint32_t cond;
    uint32_t result = 0;

    cond = *(uint8_t *)(object + 2) & 1;
    if (CALL_CDECL(0x56cac0, cond, 0x3eb, slot) == 0) {
        cond = *(uint8_t *)(object + 2) & 1;
        if (CALL_CDECL(0x56cac0, cond, 0x40a, slot) == 0)
            return 0;
    }

    cond = *(uint8_t *)(object + 2) & 1;
    result = CALL_CDECL(0x575d50, object, cond, slot);
    return result & 0xffff0000u;
}
