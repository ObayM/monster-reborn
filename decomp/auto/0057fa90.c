#include "../decomp.h"

/* returns whether the sum of two game queries is at least 2 */
GAME_FN(0x57fa90, CDECLCALL, uint32_t, sub_57fa90_57fa90, (void)) {
    int32_t first = (int32_t)CALL_CDECL(0x56a320, 1, 0, 1, 1);
    int32_t second = (int32_t)CALL_CDECL(0x56a320, 0, 0, 1, 1);
    uint32_t sum = (uint32_t)first + (uint32_t)second;
    return ((int32_t)sum >= 2) ? 1u : 0u;
}
