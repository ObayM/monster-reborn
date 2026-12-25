#include "../decomp.h"

/* tears down an object's element array and two list-like sub-objects, resetting vtable pointers to base classes */
GAME_FN(0x4a86c0, THISCALL, void, RectList_Destruct, (uint8_t *self))
{
    uint32_t end, ref;

    FIELD(uint32_t, self, 0x00) = ADDR(RectList_Vtable);
    end = FIELD(uint32_t, self, 0x44);
    ref = FIELD(uint32_t, self, 0x40);
    if (ref != end) {
        do {
            uint32_t vtbl = FIELD(uint32_t, (uint8_t *)ref, 0x00);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x00), ref, 0);
            ref += 0x10;
        } while (ref != end);
    }
    CALL(Mem_Free, FIELD(uint32_t, self, 0x40));
    FIELD(uint32_t, self, 0x40) = 0;
    FIELD(uint32_t, self, 0x44) = 0;
    FIELD(uint32_t, self, 0x48) = 0;

    {
        /* the scores SharedArray: detach it from its ring, then leave an empty PacketBase */
        uint8_t *scores = self + 0x1c;
        uint32_t node = FIELD(uint32_t, scores, 0x10);
        FIELD(uint32_t, scores, 0x00) = ADDR(ScoreArray_Vtable);
        if (node != 0) {
            if ((uint8_t *)node == scores) {
                CALL(Mem_Free, FIELD(uint32_t, scores, 0x04));
            } else {
                uint32_t prev = FIELD(uint32_t, scores, 0x14);
                FIELD(uint32_t, (uint8_t *)node, 0x14) = prev;
                uint32_t prev2 = FIELD(uint32_t, scores, 0x14);
                uint32_t next = FIELD(uint32_t, scores, 0x10);
                FIELD(uint32_t, (uint8_t *)prev2, 0x10) = next;
            }
            FIELD(uint32_t, scores, 0x14) = 0;
            FIELD(uint32_t, scores, 0x10) = 0;
        }
        FIELD(uint32_t, scores, 0x04) = 0;
        FIELD(uint32_t, scores, 0x0c) = 0;
        FIELD(uint32_t, scores, 0x00) = ADDR(PacketBase_Vtable);
    }

    {
        /* the work SharedArray, the same teardown */
        uint8_t *work = self + 0x04;
        uint32_t node = FIELD(uint32_t, work, 0x10);
        FIELD(uint32_t, work, 0x00) = ADDR(RectArray_Vtable);
        if (node != 0) {
            if ((uint8_t *)node == work) {
                CALL(Mem_Free, FIELD(uint32_t, work, 0x04));
            } else {
                uint32_t prev = FIELD(uint32_t, work, 0x14);
                FIELD(uint32_t, (uint8_t *)node, 0x14) = prev;
                uint32_t prev2 = FIELD(uint32_t, work, 0x14);
                uint32_t next = FIELD(uint32_t, work, 0x10);
                FIELD(uint32_t, (uint8_t *)prev2, 0x10) = next;
            }
            FIELD(uint32_t, work, 0x14) = 0;
            FIELD(uint32_t, work, 0x10) = 0;
        }
        FIELD(uint32_t, work, 0x04) = 0;
        FIELD(uint32_t, work, 0x0c) = 0;
        FIELD(uint32_t, work, 0x00) = ADDR(PacketBase_Vtable);
    }
}
