#include "../decomp.h"

/* builds a 20-byte zeroed record with a 16-bit value and a 1-bit flag, then passes it to sub_576960 */
GAME_FN(0x5777f0, CDECLCALL, uint32_t, sub_5777f0, (uint32_t flag, uint32_t value, uint32_t arg)) {
    volatile uint8_t buf[0x14];
    FIELD(uint32_t, buf, 4) = 0;
    FIELD(uint16_t, buf, 0) = (uint16_t)value;
    FIELD(uint16_t, buf, 2) = (uint16_t)(flag & 1);
    FIELD(uint32_t, buf, 8) = 0;
    FIELD(uint32_t, buf, 0xc) = 0;
    FIELD(uint32_t, buf, 0x10) = 0;
    return CALL_CDECL(0x576960, (uint32_t)(uintptr_t)buf, arg, 0xe, 2);
}
