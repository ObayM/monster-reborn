#include "../decomp.h"

GAME_FN(0x5bd090, CDECLCALL, uint32_t, Net_Send, (uint32_t param_1, uint32_t param_2, int32_t param_3)) {
    uint8_t *buf = (uint8_t *)guest_frame() + 8;
    *(uint16_t *)(void *)buf = (uint16_t)param_1;
    if (param_3 > 0) {
        CALL(MemCopy, (uint32_t)(uintptr_t)(buf + 2), param_2, (uint32_t)param_3);
    }
    CALL(Net_CountUnanswered, param_1 & 0xffffu, 1u);
    return CALL(Net_SendPacket, (uint32_t)(uintptr_t)buf, (uint32_t)param_3 + 2u);
}
