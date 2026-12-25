#include "../decomp.h"

/* destructor: drains queued segments, resets the block cursors, then tears down two embedded list members */
GAME_FN(0x4118f0, THISCALL, void, SceneScript_Destruct, (uint32_t self)) {
    while (FIELD(uint32_t, self, 0x5c) != 0) {
        uint32_t old = FIELD(uint32_t, self, 0x3c);
        FIELD(uint32_t, self, 0x3c) = old + 0x14;
        CALL(SharedRef_DestructScene, old);

        uint32_t n = FIELD(uint32_t, self, 0x5c) - 1;
        FIELD(uint32_t, self, 0x5c) = n;
        if (n == 0 || FIELD(uint32_t, self, 0x3c) == FIELD(uint32_t, self, 0x38)) {
            uint32_t p = FIELD(uint32_t, self, 0x40);
            FIELD(uint32_t, self, 0x40) = p + 4;
            CALL(Mem_Free, FIELD(uint32_t, p, 0));

            if (FIELD(uint32_t, self, 0x5c) == 0) {
                uint32_t tmp[4];
                CALL(Deque_ConstructIterator, tmp);
                FIELD(uint32_t, self, 0x34) = tmp[0];
                FIELD(uint32_t, self, 0x38) = tmp[1];
                FIELD(uint32_t, self, 0x3c) = tmp[2];
                FIELD(uint32_t, self, 0x40) = tmp[3];
                FIELD(uint32_t, self, 0x44) = tmp[0];
                FIELD(uint32_t, self, 0x48) = tmp[1];
                FIELD(uint32_t, self, 0x4c) = tmp[2];
                FIELD(uint32_t, self, 0x50) = tmp[3];
                CALL(Mem_Free, FIELD(uint32_t, self, 0x54));
            } else {
                uint32_t q = FIELD(uint32_t, self, 0x40);
                uint32_t tmp[4];
                CALL(Deque_InitIterator, tmp, FIELD(uint32_t, q, 0), q);
                FIELD(uint32_t, self, 0x34) = tmp[0];
                FIELD(uint32_t, self, 0x38) = tmp[1];
                FIELD(uint32_t, self, 0x3c) = tmp[2];
                FIELD(uint32_t, self, 0x40) = tmp[3];
            }
        }
    }

    FIELD(uint32_t, self, 0x1c) = STR(0x5da678, "@'A");
    uint32_t a = FIELD(uint32_t, self, 0x24);
    if (a != 0) {
        if (a == self + 0x1c) {
            uint32_t obj = FIELD(uint32_t, self, 0x20);
            if (obj != 0) {
                uint32_t vtbl = FIELD(uint32_t, obj, 0);
                CALL_THIS(FIELD(uint32_t, vtbl, 0x1c), obj, 1);
            }
        } else {
            FIELD(uint32_t, a, 0x0c) = FIELD(uint32_t, self, 0x28);
            uint32_t b2 = FIELD(uint32_t, self, 0x28);
            uint32_t a2 = FIELD(uint32_t, self, 0x24);
            FIELD(uint32_t, b2, 0x08) = a2;
        }
        FIELD(uint32_t, self, 0x28) = 0;
        FIELD(uint32_t, self, 0x24) = 0;
    }
    FIELD(uint32_t, self, 0x20) = 0;
    FIELD(uint32_t, self, 0x1c) = ADDR(SharedRef_BaseVtable);

    uint32_t c = FIELD(uint32_t, self, 0x0c);
    FIELD(uint32_t, self, 0x04) = STR(0x5da670, " 'A");
    if (c != 0) {
        if (c == self + 0x04) {
            CALL(Mem_Free, FIELD(uint32_t, self, 0x08));
        } else {
            FIELD(uint32_t, c, 0x0c) = FIELD(uint32_t, self, 0x10);
            uint32_t d2 = FIELD(uint32_t, self, 0x10);
            uint32_t c2 = FIELD(uint32_t, self, 0x0c);
            FIELD(uint32_t, d2, 0x08) = c2;
        }
        FIELD(uint32_t, self, 0x10) = 0;
        FIELD(uint32_t, self, 0x0c) = 0;
    }
    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x04) = ADDR(SharedRef_BaseVtable);
}
