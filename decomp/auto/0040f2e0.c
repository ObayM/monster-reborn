#include "../decomp.h"

/* returns (value from sub_40f2d0() + 11) * 100 */
GAME_FN(0x40f2e0, CDECLCALL, int32_t, sub_40f2e0, (void)) {
    int32_t v = (int32_t)CALL_CDECL(0x40f2d0);
    return (v + 0xb) * 100;
}
