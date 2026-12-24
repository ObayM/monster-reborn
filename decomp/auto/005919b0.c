#include "../decomp.h"

/* looks up a card id in two tables and returns 2, 3, or 0 if not found */
GAME_FN(0x5919b0, CDECLCALL, uint32_t, sub_5919b0, (uint32_t param_1)) {
    uint16_t id = (uint16_t)CALL_CDECL(0x4022e0, param_1);
    if (id >= 2000) {
        id = (uint16_t)(id - 2000);
    }
    uint32_t p = 0x5ecf10;
    do {
        if (id == *(uint16_t *)p) {
            return 2;
        }
        p += 6;
    } while ((int32_t)p < 0x5ed048);
    p = 0x5ed048;
    do {
        if (id == *(uint16_t *)p) {
            return 3;
        }
        p += 8;
    } while ((int32_t)p < 0x5ed060);
    return 0;
}
