#include "../decomp.h"

/* returns the 16-bit field at offset 0x10 of the object stored at 0x5f2fdc, or 0 if unset
   (the upper half of EAX keeps the leftover pointer bits, as the 16-bit store leaves them) */
GAME_FN(0x5beeb0, CDECLCALL, uint32_t, sub_5beeb0, (void)) {
    uint32_t p = GAME_VAR(uint32_t, 0x5f2fdc);
    if (p != 0) {
        return (p & 0xffff0000u) | (uint32_t)*(uint16_t *)(p + 0x10);
    }
    return 0;
}
