#include "../decomp.h"

/* builds a temporary 12-byte object from a value and passes it to another routine */
GAME_FN(0x5cd30b, CDECLCALL, uint32_t, ExtFloat_ValueToDouble, (uint32_t param_1, uint32_t param_2)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    CALL(Float_ParseDecimal, (uint32_t)frame, (uint32_t)(frame + 0x18), param_2, 0, 0, 0, 0);
    return CALL(ExtFloat_ToDouble, (uint32_t)frame, param_1);
}
