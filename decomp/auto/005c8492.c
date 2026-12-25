#include "../decomp.h"

/* advances the pointer by 4 and reads the word before the new position; the high half of the result comes
   from the pointer value itself (x86 partial-register write to AX) */
GAME_FN(0x5c8492, CDECLCALL, uint32_t, Ptr_AdvanceReadPrevWord, (uint32_t *pos)) {
    uint32_t next = *pos + 4;
    *pos = next;
    return (next & 0xffff0000u) | (uint32_t)*(uint16_t *)(next - 4);
}
