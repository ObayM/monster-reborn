#include "../decomp.h"

/* Converts through ExtFloat_Convert with the built-in descriptor for doubles. */
GAME_FN(0x5cd2df, CDECLCALL, uint32_t, ExtFloat_ToDouble, (uint32_t src, uint32_t out)) {
    return CALL(ExtFloat_Convert, src, out, ADDR(ExtFloat_DoubleFlag));
}
