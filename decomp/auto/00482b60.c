#include "../decomp.h"

/* inserts a shared-ref value into a vector, then links or releases the stored object */
GAME_FN(0x482b60, THISCALL, void, Vector_PushKeyRef, (uint32_t self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    volatile uint32_t *o = STACK_ARGS(uint32_t, 0);   /* the by-value argument, filled by the insert */
    CALL(Vector_InsertKeyRefs, self, FIELD(uint32_t, self, 8), 1, (uint32_t)o);
    uint32_t v = o[2];
    o[0] = ADDR(RegKeyRef_Vtable);
    if (v != 0) {
        if (v == (uint32_t)o) {
            uint32_t s = o[1];
            if (s != 0) {
                uint32_t str = FIELD(uint32_t, s, 8);
                if (str != 0) {
                    uint32_t cnt = str - 1;
                    uint8_t al = FIELD(uint8_t, cnt, 0);
                    if (al == 0 || al == 0xff) {
                        CALL(Mem_Free, cnt);
                    } else {
                        FIELD(uint8_t, cnt, 0) = (uint8_t)(al - 1);
                    }
                }
                FIELD(uint32_t, s, 8) = 0;
                FIELD(uint32_t, s, 0xc) = 0;
                FIELD(uint32_t, s, 0x10) = 0;
                CALL(Mem_Free, s);
                return;
            }
        } else {
            FIELD(uint32_t, v, 0xc) = o[3];
            FIELD(uint32_t, o[3], 8) = o[2];
        }
    }
}
