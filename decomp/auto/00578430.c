#include "../decomp.h"

/* posts an event whose code depends on whether param_1 is zero, carrying the id of card param_2 */
GAME_FN(0x578430, CDECLCALL, uint32_t, sub_578430, (uint32_t param_1, uint32_t param_2)) {
    uint32_t id = CALL_CDECL(0x4022e0, param_2, 1, 0);
    uint32_t code = (param_1 != 0 ? 0x8000u : 0u) | 0x75u;
    return CALL_CDECL(0x5b9170, code, id, 1, 0);
}
