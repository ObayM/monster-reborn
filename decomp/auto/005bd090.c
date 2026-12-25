#include "../decomp.h"

GAME_FN(0x5bd090, CDECLCALL, uint32_t, Net_Send, (uint32_t message, uint32_t data, int32_t length)) {
    /* the message and its data go out from a buffer in the original's own stack frame */
    uint8_t *buf = (uint8_t *)guest_frame() + 8;
    *(uint16_t *)buf = (uint16_t)message;
    if (length > 0) {
        CALL(MemCopy, buf + 2, data, length);
    }
    CALL(Net_CountUnanswered, message & 0xffff, 1);
    return CALL(Net_SendPacket, buf, (uint32_t)length + 2);
}
