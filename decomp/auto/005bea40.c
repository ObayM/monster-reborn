#include "../decomp.h"

/* builds a 16-bit value with one bit set at position (result of 0x40f2d0 & 31); upper 16 bits of EAX left over from the call */
GAME_FN(0x5bea40, CDECLCALL, uint32_t, sub_5bea40, (void)) {
    uint32_t v = CALL_CDECL(0x40f2d0);
    uint32_t edx = 1u << (v & 0x1f);
    return (v & 0xffff0000u) | (edx & 0xffffu);
}
