#include "../decomp.h"

/* appends a number as decimal digits, using the caller's frame as scratch space */
GAME_FN(0x5bdec0, CDECLCALL, uint32_t, Text_AppendNumber, (uint32_t dst, int32_t value)) {
    uint8_t *buf = (uint8_t *)guest_frame() + 0x08;
    int32_t pos = 15;
    int32_t rest = value;
    buf[15] = 0;
    do {
        int32_t digit = rest % 10;
        pos--;
        buf[pos] = (uint8_t)(digit + 0x30);
        rest = rest / 10;
    } while (rest != 0);
    return CALL(Text_Append, dst, (uint32_t)(buf + pos));
}
