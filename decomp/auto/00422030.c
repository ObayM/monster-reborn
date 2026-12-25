#include "../decomp.h"

/* destructor: releases the embedded object at +0x14, its sub-object at +0x94, and the shared string buffer at +0x08 */
GAME_FN(0x422030, THISCALL, void, LanGame_Destruct, (uint32_t *self)) {
    FIELD(uint32_t, self, 0x14) = 0x5da90c;

    CALL(Font_Destruct, (uint32_t *)((char *)self + 0x94));
    CALL(Surface_Destruct, (uint32_t *)((char *)self + 0x14));

    {
        uint32_t p = FIELD(uint32_t, self, 0x08);
        if (p != 0) {
            char *ref = (char *)(p - 1);
            char c = *ref;
            if (c == 0 || c == (char)0xff) {
                CALL(Mem_Free, ref);
            } else {
                *ref = (char)(c - 1);
            }
        }
    }

    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
}
