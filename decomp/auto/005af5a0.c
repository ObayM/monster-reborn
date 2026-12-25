#include "../decomp.h"

GAME_FN(0x5af5a0, CDECLCALL, int32_t, Cpu_PickCard, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    uint32_t masked = param3 & 0xffff;
    uint32_t cardId = CALL(Card_Kind, param2);
    uint32_t valid = CALL(Selection_Build, param1, cardId, masked);
    if (valid == 0) {
        return -1;
    }
    int32_t handle = (int32_t)CALL(Cpu_ChooseFromSelection, param1, param2, param3);
    if (handle < 0) {
        return -1;
    }
    CALL(Selection_Pick, (uint32_t)handle);
    return handle;
}
