#include "../decomp.h"

GAME_FN(0x5bdec0, CDECLCALL, uint32_t, Text_AppendNumber, (uint32_t arg1, int32_t arg2)) {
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
    return CALL(Text_Append, arg1, (uint32_t)(buf + esi));
}
