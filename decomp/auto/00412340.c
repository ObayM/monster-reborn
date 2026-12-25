#include "../decomp.h"

/* detaches this node from its shared-ref ring (deleting the object if it is the last holder) and retags it with the base vtable */
GAME_FN(0x412340, THISCALL, void, SharedRef_DestructScene, (uint32_t *self)) {
    uint32_t *next;
    self[0] = STR(0x5da678, "@'A");
    next = (uint32_t *)self[2];
    if (next != NULL) {
        if (next == self) {
            uint32_t *obj = (uint32_t *)self[1];
            if (obj != NULL) {
                CALL_THIS(((uint32_t *)*obj)[7], obj, 1);
            }
        } else {
            next[3] = self[3];
            ((uint32_t *)self[3])[2] = self[2];
        }
        self[3] = 0;
        self[2] = 0;
    }
    self[1] = 0;
    self[0] = ADDR(SharedRef_BaseVtable);
}
