#include "../decomp.h"

/* Converts through ExtFloat_Convert with the built-in descriptor for floats. */
GAME_FN(0x5cd2f5, CDECLCALL, uint32_t, ExtFloat_ToFloat, (uint32_t src, uint32_t out)) {
    return CALL(ExtFloat_Convert, src, out, ADDR(ExtFloat_FloatFlag));
}
