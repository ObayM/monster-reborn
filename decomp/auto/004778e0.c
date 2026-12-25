#include "../decomp.h"

/* shared-ref destructor: resets vtable, releases object if last reference on circular list */
GAME_FN(0x4778e0, THISCALL, void, SharedRef_DestructNumber, (uint32_t *self)) {
    uint32_t *next = (uint32_t *)self[2];
    self[0] = STR(0x5db9a8, "P}G");
    if (next != NULL) {
        if (next == self) {
            CALL(Mem_Free, self[1]);
            self[3] = 0;
            self[2] = 0;
            self[1] = 0;
            self[0] = ADDR(SharedRef_BaseVtable);
            return;
        }
        next[3] = self[3];
        FIELD(uint32_t, self[3], 8) = self[2];
        self[3] = 0;
        self[2] = 0;
    }
    self[1] = 0;
    self[0] = ADDR(SharedRef_BaseVtable);
}
