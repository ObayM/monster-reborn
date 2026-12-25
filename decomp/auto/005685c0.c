#include "../decomp.h"

/* returns 1 if card id is in 0x605..0x608 or a check passes, else calls 0x56b440 with -1 */
GAME_FN(0x5685c0, CDECLCALL, uint32_t, sub_5685c0, (uint32_t param_1)) {
    uint32_t id = CALL(Card_GetId, param_1) & 0xffff;
    if ((int32_t)id >= 0x605 && (int32_t)id <= 0x608) {
        return 1;
    }
    if (CALL(sub_5709d0, 0, 0x520) != 0) {
        return 1;
    }
    return CALL(sub_56b440, param_1, 0xffffffff);
}
