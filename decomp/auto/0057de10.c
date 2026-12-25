#include "../decomp.h"

/* calls a helper using flag bit 1 of the byte at offset 2 of the given object */
GAME_FN(0x57de10, CDECLCALL, uint32_t, sub_57de10, (uint32_t param_1)) {
    uint32_t flag = FIELD(uint8_t, param_1, 2) & 1;
    CALL(Question_DiscardRandom, flag, 0, 1);
    return 1;
}
