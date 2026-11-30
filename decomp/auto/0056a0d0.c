#include "../decomp.h"

/* returns 0 if the card id at slot is 0x781 or 0x782, else defers to 0x56a140 */
GAME_FN(0x56a0d0, CDECLCALL, uint32_t, sub_56a0d0_56a0d0, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint16_t v = GAME_VAR(uint16_t, 0xa55d74 + p3 * 0x90 + (p2 & 1) * 0xd44);
    uint32_t id = CALL_CDECL(0x4022e0, (uint32_t)(v & 0xfff)) & 0xffff;
    if ((int32_t)id >= 0x781 && (int32_t)id <= 0x782) {
        return 0;
    }
    return CALL_CDECL(0x56a140, p1, p2, p3);
}
