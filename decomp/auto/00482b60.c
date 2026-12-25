#include "../decomp.h"

/* pushes a shared-ref value into a vector, then removes the stack copy from its ring, freeing the object if it was alone */
GAME_FN(0x482b60, THISCALL, void, Vector_PushKeyRef, (uint32_t self, uint32_t value_vtbl, uint32_t value_obj, uint32_t value_next, uint32_t value_prev)) {
    volatile uint32_t *value = STACK_ARGS(uint32_t, 0);   /* the by-value argument, filled by the insert */
    CALL(Vector_InsertKeyRefs, self, FIELD(uint32_t, self, 8), 1, (uint32_t)value);
    uint32_t next = value[2];
    value[0] = ADDR(RegKeyRef_Vtable);
    if (next != 0) {
        if (next == (uint32_t)value) {
            uint32_t obj = value[1];
            if (obj != 0) {
                uint32_t text = FIELD(uint32_t, obj, 8);
                if (text != 0) {
                    uint32_t users = text - 1;
                    uint8_t uses = FIELD(uint8_t, users, 0);
                    if (uses == 0 || uses == 0xff) {
                        CALL(Mem_Free, users);
                    } else {
                        FIELD(uint8_t, users, 0) = (uint8_t)(uses - 1);
                    }
                }
                FIELD(uint32_t, obj, 8) = 0;
                FIELD(uint32_t, obj, 0xc) = 0;
                FIELD(uint32_t, obj, 0x10) = 0;
                CALL(Mem_Free, obj);
                return;
            }
        } else {
            FIELD(uint32_t, next, 0xc) = value[3];
            FIELD(uint32_t, value[3], 8) = value[2];
        }
    }
}
