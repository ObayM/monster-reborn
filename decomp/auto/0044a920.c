#include "../decomp.h"

/* runs a request on the object at this+0x14, dispatches on param_2, releases the refcounted buffer param_4 */
GAME_FN(0x44a920, THISCALL, uint32_t, DeckStore_LoadDeck, (uint8_t *self, int32_t mode, uint32_t p3, uint8_t *buf, uint32_t p5, uint32_t p6, uint32_t p7)) {
    uint32_t obj[4];
    uint32_t res;
    uint32_t cnt;

    obj[0] = 0;
    *(uint8_t *)&obj[0] = (uint8_t)p3;
    obj[1] = 0;
    obj[2] = 0;
    obj[3] = 0;
    CALL(String_AssignSub, obj, STACK_ARGS(uint32_t, 1), 0, String_NoPosition);
    res = CALL(ByteBuffer_LoadFile, self + 0x14, obj[0], obj[1], obj[2], obj[3]);
    FIELD(uint32_t, self, 0x88) = res;
    if (res == 0) {
        FIELD(uint8_t, self, 0x28) = 0;
        FIELD(uint32_t, self, 0x2c) = 0;
        if (mode == 0) {
            res = CALL(DeckStore_ReadMyDeck, self, p7);
            FIELD(uint32_t, self, 0x88) = res;
        } else if (mode == 1) {
            res = CALL(DeckStore_ReadOpponentDeck, self);
            FIELD(uint32_t, self, 0x88) = res;
        }
    }
    CALL(ByteBuffer_BeginWrite, self + 0x14);
    res = FIELD(uint32_t, self, 0x88);
    if (buf != 0) {
        cnt = buf[-1];
        if (cnt == 0 || cnt == 0xff) {
            CALL(Mem_Free, buf - 1);
        } else {
            buf[-1] = (uint8_t)(cnt - 1);
        }
    }
    return res;
}
