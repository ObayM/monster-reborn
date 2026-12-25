#include "../decomp.h"

/* returns nonzero if FUN_0056da10 result is non-negative */
GAME_FN(0x56db30, CDECLCALL, uint32_t, sub_56db30, (uint32_t a, uint32_t b, uint32_t c)) {
    int32_t r = (int32_t)CALL(Field_FindSlotByCardId, a, b, c);
    return r >= 0;
}
