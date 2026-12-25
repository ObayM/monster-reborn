#include "../decomp.h"

/* shared-ref destructor: releases the object on a circular list, freeing its string buffer when last owner */
GAME_FN(0x543df0, THISCALL, void, SharedRef_DestructArchive, (uint32_t *self)) {
    uint32_t *next = (uint32_t *)self[2];
    self[0] = ADDR(SharedRef_ArchiveVtable);
    if (next == NULL) {
        self[1] = 0;
        self[0] = ADDR(SharedRef_BaseVtable);
        return;
    }
    if (next == self) {
        uint8_t *obj = (uint8_t *)self[1];
        if (obj != NULL) {
            uint32_t buf;
            FIELD(uint32_t, obj, 0x14) = STR(0x5dc8a8, "@@T");
            buf = FIELD(uint32_t, obj, 0x18);
            if (buf != 0 && FIELD(uint8_t, obj, 0x1c) != 0) {
                CALL(Mem_Free, buf);
                FIELD(uint8_t, obj, 0x1c) = 0;
            }
            FIELD(uint32_t, obj, 0x18) = 0;
            {
                uint8_t *p = (uint8_t *)FIELD(uint32_t, obj, 0x4);
                if (p != NULL) {
                    uint8_t c = p[-1];
                    if (c == 0 || c == 0xff) {
                        CALL(Mem_Free, p - 1);
                    } else {
                        p[-1] = (uint8_t)(c - 1);
                    }
                }
            }
            FIELD(uint32_t, obj, 0x4) = 0;
            FIELD(uint32_t, obj, 0x8) = 0;
            FIELD(uint32_t, obj, 0xc) = 0;
            CALL(Mem_Free, obj);
        }
    } else {
        next[3] = self[3];
        FIELD(uint32_t, self[3], 8) = self[2];
    }
    self[3] = 0;
    self[2] = 0;
    self[1] = 0;
    self[0] = ADDR(SharedRef_BaseVtable);
}
