#include "../decomp.h"

/* returns a value derived from the 20-bit-field result: 0 for 0x15..0x17, 4000 for 0x18, else bits 9..17 of the other getter times 10 */
GAME_FN(0x4027b0, CDECLCALL, uint32_t, sub_4027b0_4027b0, (uint32_t value)) {
    uint32_t t = CALL_CDECL(0x4025d0, value) & 0xffff;
    if ((int32_t)t >= 0x15) {
        if ((int32_t)t <= 0x17) {
            return 0;
        }
        if (t == 0x18) {
            return 4000;
        }
    }
    uint32_t r = CALL_CDECL(0x4025f0, value);
    return ((r >> 9) & 0x1ff) * 10;
}
