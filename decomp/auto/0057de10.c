#include "../decomp.h"

GAME_FN(0x57de10, CDECLCALL, uint32_t, Cost_VanitysFiend, (uint32_t param_1)) {
    uint32_t flag = FIELD(uint8_t, param_1, 2) & 1;
    CALL(Question_DiscardRandom, flag, 0, 1);
    return 1;
}
