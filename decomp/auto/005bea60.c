#include "../decomp.h"

/* returns (1 << ((sub_40f2d0() + 1) & 31)) - 1 */
GAME_FN(0x5bea60, CDECLCALL, uint32_t, sub_5bea60, (void)) {
    uint32_t v = CALL_CDECL(0x40f2d0);
    return (1u << ((v + 1) & 0x1f)) - 1;
}
