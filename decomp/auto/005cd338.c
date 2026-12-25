#include "../decomp.h"

/* Parses a decimal number into a temporary extended float, then converts it to a float. */
GAME_FN(0x5cd338, CDECLCALL, uint32_t, ExtFloat_ValueToFloat, (uint32_t out, uint32_t input)) {
    uint32_t value[3];
    CALL(Float_ParseDecimal, value, &input, input, 0, 0, 0, 0);
    return CALL(ExtFloat_ToFloat, value, out);
}
