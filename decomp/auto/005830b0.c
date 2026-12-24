#include "../decomp.h"

/* checks whether the card selected by id/flags on the given side has an available usable slot */
GAME_FN(0x5830b0, CDECLCALL, uint32_t, CardSel_Check_5830b0, (uint8_t *p)) {
    uint32_t id = *(uint16_t *)p;
    uint32_t side = 1u - (p[2] & 1u);
    uint32_t v = CALL_CDECL(0x4022e0, id, 0);
    if (CALL_CDECL(0x599e30, side, v) != 0) {
        if ((int32_t)CALL_CDECL(0x56a000, side) > 0) {
            if (CALL_CDECL(0x570b40, side) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
