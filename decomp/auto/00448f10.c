#include "../decomp.h"

/* destroys the shared-reference object, unlinking it from its partner list and resetting its vtable */
GAME_FN(0x448f10, THISCALL, void, SharedRef_DestructNoticeWindow, (uint32_t *self)) {
    self[0] = ADDR(NoticeWindowRef_Vtable);

    if (self[2] != 0) {
        if (self[2] == (uint32_t)self) {
            uint32_t obj = self[1];
            if (obj != 0) {
                CALL_THIS(((uint32_t *)(*(uint32_t *)obj))[0], (void *)obj, 1);
            }
        } else {
            uint32_t node = self[2];
            uint32_t prev = self[3];
            *(uint32_t *)(node + 0xc) = prev;

            uint32_t prev2 = self[3];
            uint32_t node2 = self[2];
            *(uint32_t *)(prev2 + 0x8) = node2;
        }
        self[3] = 0;
        self[2] = 0;
    }

    self[1] = 0;
    self[0] = ADDR(SharedRef_BaseVtable);
}
