#include "../decomp.h"

/* validates a card, creates an entry, and finalizes it, returning its handle or -1 */
GAME_FN(0x5af5a0, CDECLCALL, int32_t, sub_5af5a0, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    uint32_t masked = param3 & 0xffff;
    uint32_t cardId = CALL(Card_GetId, param2);
    uint32_t valid = CALL(Selection_Build, param1, cardId, masked);
    if (valid == 0) {
        return -1;
    }
    int32_t handle = (int32_t)CALL(Duel_SelectCard, param1, param2, param3);
    if (handle < 0) {
        return -1;
    }
    CALL(sub_40caa0, (uint32_t)handle);
    return handle;
}
