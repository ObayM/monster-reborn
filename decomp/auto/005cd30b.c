#include "../decomp.h"

/* Parses a decimal number into a temporary extended float, then converts it to a double. */
GAME_FN(0x5cd30b, CDECLCALL, uint32_t, ExtFloat_ValueToDouble, (uint32_t out, uint32_t input)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    CALL(Float_ParseDecimal, frame, (uint32_t *)(frame + 0x18), input, 0, 0, 0, 0);
    return CALL(ExtFloat_ToDouble, frame, out);
}
