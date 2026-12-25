#include "../decomp.h"

/* builds a temporary 12-byte object from a value and passes it to another routine */
GAME_FN(0x5cd30b, CDECLCALL, uint32_t, sub_5cd30b, (uint32_t param_1, uint32_t param_2)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    CALL(ParseFloat12_5cea18, (uint32_t)frame, (uint32_t)(frame + 0x18), param_2, 0, 0, 0, 0);
    return CALL(sub_5cd2df, (uint32_t)frame, param_1);
}
