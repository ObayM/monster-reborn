#include "../decomp.h"

/* returns 0x7f after clearing mode bits when the object is idle and video is in 8-bit mode, else 0 */
GAME_FN(0x589970, CDECLCALL, uint32_t, sub_589970_589970, (uint8_t *p1)) {
    if ((p1[4] & 4) != 0)
        return 0;
    if (GAME_VAR(uint8_t, 0xa55c8a) != 0x80)
        return 0;
    CALL_CDECL(0x576940, (uint16_t *)p1, 0x7ff07ff);
    return 0x7f;
}
