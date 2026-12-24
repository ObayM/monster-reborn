#include "../decomp.h"

/* formats a signed 32-bit integer into the original stack buffer and passes it to FUN_005bde70 */
GAME_FN(0x5bdec0, CDECLCALL, uint32_t, FormatInt_5bdec0, (uint32_t arg1, int32_t arg2)) {
    uint8_t *buf = (uint8_t *)guest_frame() + 0x08;
    int32_t esi = 15;
    int32_t v = arg2;
    buf[15] = 0;
    do {
        int32_t rem = v % 10;
        esi--;
        buf[esi] = (uint8_t)(rem + 0x30);
        v = v / 10;
    } while (v != 0);
    return CALL_CDECL(0x5bde70, arg1, (uint32_t)(buf + esi));
}
