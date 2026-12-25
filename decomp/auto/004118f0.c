#include "../decomp.h"

/* destructor: drains queued segments, resets the block cursors, then tears down two embedded list members */
GAME_FN(0x4118f0, THISCALL, void, SceneScript_Destruct, (uint32_t self)) {
    /* a deque of 0x14-byte segments: iterators at 0x34 and 0x44, block map at 0x54, count at 0x5c */
    while (FIELD(uint32_t, self, 0x5c) != 0) {
        uint32_t segment = FIELD(uint32_t, self, 0x3c);
        FIELD(uint32_t, self, 0x3c) = segment + 0x14;
        CALL(SharedRef_DestructScene, segment);

        uint32_t remaining = FIELD(uint32_t, self, 0x5c) - 1;
        FIELD(uint32_t, self, 0x5c) = remaining;
        if (remaining == 0 || FIELD(uint32_t, self, 0x3c) == FIELD(uint32_t, self, 0x38)) {
            uint32_t mapSlot = FIELD(uint32_t, self, 0x40);
            FIELD(uint32_t, self, 0x40) = mapSlot + 4;
            CALL(Mem_Free, FIELD(uint32_t, mapSlot, 0));

            if (FIELD(uint32_t, self, 0x5c) == 0) {
                uint32_t iter[4];
                CALL(Deque_ConstructIterator, iter);
                FIELD(uint32_t, self, 0x34) = iter[0];
                FIELD(uint32_t, self, 0x38) = iter[1];
                FIELD(uint32_t, self, 0x3c) = iter[2];
                FIELD(uint32_t, self, 0x40) = iter[3];
                FIELD(uint32_t, self, 0x44) = iter[0];
                FIELD(uint32_t, self, 0x48) = iter[1];
                FIELD(uint32_t, self, 0x4c) = iter[2];
                FIELD(uint32_t, self, 0x50) = iter[3];
                CALL(Mem_Free, FIELD(uint32_t, self, 0x54));
            } else {
                uint32_t iter[4];
                mapSlot = FIELD(uint32_t, self, 0x40);
                CALL(Deque_InitIterator, iter, FIELD(uint32_t, mapSlot, 0), mapSlot);
                FIELD(uint32_t, self, 0x34) = iter[0];
                FIELD(uint32_t, self, 0x38) = iter[1];
                FIELD(uint32_t, self, 0x3c) = iter[2];
                FIELD(uint32_t, self, 0x40) = iter[3];
            }
        }
    }

    FIELD(uint32_t, self, 0x1c) = ADDR(SceneRef_Vtable);
    uint32_t next = FIELD(uint32_t, self, 0x24);
    if (next != 0) {
        if (next == self + 0x1c) {
            uint32_t scene = FIELD(uint32_t, self, 0x20);
            if (scene != 0) {
                uint32_t vtbl = FIELD(uint32_t, scene, 0);
                CALL_THIS(FIELD(uint32_t, vtbl, 0x1c), scene, 1);
            }
        } else {
            FIELD(uint32_t, next, 0x0c) = FIELD(uint32_t, self, 0x28);
            uint32_t prev = FIELD(uint32_t, self, 0x28);
            uint32_t cur = FIELD(uint32_t, self, 0x24);
            FIELD(uint32_t, prev, 0x08) = cur;
        }
        FIELD(uint32_t, self, 0x28) = 0;
        FIELD(uint32_t, self, 0x24) = 0;
    }
    FIELD(uint32_t, self, 0x20) = 0;
    FIELD(uint32_t, self, 0x1c) = ADDR(BaseRef_Vtable);

    uint32_t factoryNext = FIELD(uint32_t, self, 0x0c);
    FIELD(uint32_t, self, 0x04) = ADDR(SceneFactoryRef_Vtable);
    if (factoryNext != 0) {
        if (factoryNext == self + 0x04) {
            CALL(Mem_Free, FIELD(uint32_t, self, 0x08));
        } else {
            FIELD(uint32_t, factoryNext, 0x0c) = FIELD(uint32_t, self, 0x10);
            uint32_t factoryPrev = FIELD(uint32_t, self, 0x10);
            uint32_t factoryCur = FIELD(uint32_t, self, 0x0c);
            FIELD(uint32_t, factoryPrev, 0x08) = factoryCur;
        }
        FIELD(uint32_t, self, 0x10) = 0;
        FIELD(uint32_t, self, 0x0c) = 0;
    }
    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x04) = ADDR(BaseRef_Vtable);
}
