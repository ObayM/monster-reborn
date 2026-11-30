#include "../decomp.h"

/* returns 2 if 0x494620 is non-zero, 3 if 0x494470 is non-zero, else 0 */
GAME_FN(0x4946e0, CDECLCALL, uint32_t, sub_4946e0, (void)) {
    if (CALL_CDECL(0x494620)) {
        return 2;
    }
    if (CALL_CDECL(0x494470)) {
        return 3;
    }
    return 0;
}
