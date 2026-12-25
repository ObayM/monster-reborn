#include "../decomp.h"

GAME_FN(0x58d590, CDECLCALL, uint16_t, Run_HornOfHeaven, (uint8_t *obj)) {
    if ((FIELD(uint8_t, obj, 0x4) & 4) == 0) {
        uint16_t v = FIELD(uint16_t, obj, 0x10);
        CALL(Event_Post,
                   (((uint32_t)v & 0xff01u) << 7) | 0xb1u,
                   ((uint32_t)v >> 9) & 0xfu,
                   1u, 0u);
        v = FIELD(uint16_t, obj, 0x10);
        CALL(Place_DestroyNegated, (uint32_t)obj,
                   ((uint32_t)v >> 8) & 1u,
                   ((uint32_t)v >> 9) & 0xfu);
    }
    return 0;
}
