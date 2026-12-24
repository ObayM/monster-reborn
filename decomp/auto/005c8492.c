#include "../decomp.h"

/* advances the pointer stored at *p by 4 bytes and returns the 16-bit word just before the new position,
   with the upper half of the result taken from the pointer value (x86 partial-register write to AX) */
GAME_FN(0x5c8492, CDECLCALL, uint32_t, Ptr_AdvanceReadPrevWord_5c8492, (uint32_t *p)) {
    uint32_t v = *p + 4;
    *p = v;
    return (v & 0xffff0000u) | (uint32_t)*(uint16_t *)(v - 4);
}
