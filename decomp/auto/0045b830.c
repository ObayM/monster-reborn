#include "../decomp.h"

/* shared-reference release: last holder tears down a refcounted-element vector and frees it */
GAME_FN(0x45b830, THISCALL, void, SharedVecRef_Release, (uint8_t *self)) {
    uint8_t *next = FIELD(uint8_t *, self, 8);
    if (next == NULL) {
        FIELD(uint32_t, self, 4) = 0;
        return;
    }
    if (next == self) {
        uint8_t *vec = FIELD(uint8_t *, self, 4);
        if (vec != NULL) {
            uint8_t *end = FIELD(uint8_t *, vec, 8);
            uint8_t *e = FIELD(uint8_t *, vec, 4);
            while (e != end) {
                if (FIELD(uint32_t, e, 4) != 0) {
                    uint8_t *p = (uint8_t *)CALL_THIS(AT_DecArg_45bc00, e, FIELD(uint32_t, e, 4));
                    if (*p == 0) {
                        CALL_THIS(AT_sub_45bc10, e, FIELD(uint32_t, e, 4) - 1, FIELD(uint32_t, e, 0xc) + 2);
                    } else {
                        p = (uint8_t *)CALL_THIS(AT_DecArg_45bc00, e, FIELD(uint32_t, e, 4));
                        if (*p == 0xff) {
                            CALL_THIS(AT_sub_45bc10, e, FIELD(uint32_t, e, 4) - 1, FIELD(uint32_t, e, 0xc) + 2);
                        } else {
                            p = (uint8_t *)CALL_THIS(AT_DecArg_45bc00, e, FIELD(uint32_t, e, 4));
                            *p = (uint8_t)(*p - 1);
                        }
                    }
                }
                FIELD(uint32_t, e, 4) = 0;
                FIELD(uint32_t, e, 8) = 0;
                FIELD(uint32_t, e, 0xc) = 0;
                e += 0x10;
            }
            CALL(sub_54a2d0, FIELD(uint32_t, vec, 4));
            FIELD(uint32_t, vec, 4) = 0;
            FIELD(uint32_t, vec, 8) = 0;
            FIELD(uint32_t, vec, 0xc) = 0;
            CALL(sub_54a2d0, (uint32_t)vec);
            FIELD(uint32_t, self, 0xc) = 0;
            FIELD(uint32_t, self, 8) = 0;
            FIELD(uint32_t, self, 4) = 0;
            return;
        }
    } else {
        FIELD(uint32_t, next, 0xc) = FIELD(uint32_t, self, 0xc);
        FIELD(uint32_t, FIELD(uint8_t *, self, 0xc), 8) = FIELD(uint32_t, self, 8);
    }
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 4) = 0;
}
