#include "../decomp.h"

/* destroys one of the two embedded sub-objects that share a global reference counter */
static void destroy_shared_sub_4769e0(uint8_t *p)
{
    FIELD(uint32_t, p, 0x00) = 0x5db800;
    {
        uint32_t c = GAME_VAR(uint32_t, 0x5f33a4) - 1;
        GAME_VAR(uint32_t, 0x5f33a4) = c;
        if (c == 0) {
            uint32_t obj = GAME_VAR(uint32_t, 0x5f3380);
            if (obj != 0) {
                uint32_t vtbl = FIELD(uint32_t, (uint8_t *)obj, 0x00);
                CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x34), (uint8_t *)obj, 1);
                GAME_VAR(uint32_t, 0x5f3380) = 0;
            }
        }
    }
    CALL(sub_4a9db0, p + 0x10);
    CALL(sub_45cfe0, p);
}

/* destructor: tears down the two shared sub-objects, an embedded array, a refcounted string and a vector */
GAME_FN(0x4769e0, THISCALL, uint32_t, sub_4769e0, (uint8_t *self))
{
    destroy_shared_sub_4769e0(self + 0x308);
    destroy_shared_sub_4769e0(self + 0x230);
    CALL(VectorDtorIterator_5c3c2d, self + 0xa8, 0x80, 3, 0x4a9db0);
    {
        uint32_t p = FIELD(uint32_t, self, 0x90);
        if (p != 0) {
            uint8_t *q = (uint8_t *)(p - 1);
            uint8_t c = *q;
            if (c == 0 || c == 0xff) {
                CALL(sub_54a2d0, q);
            } else {
                *q = (uint8_t)(c - 1);
            }
        }
    }
    FIELD(uint32_t, self, 0x90) = 0;
    FIELD(uint32_t, self, 0x94) = 0;
    FIELD(uint32_t, self, 0x98) = 0;
    FIELD(uint32_t, self, 0x10) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x10, 0x7fffffff);
    {
        uint32_t a = FIELD(uint32_t, self, 0x70);
        uint32_t b = FIELD(uint32_t, self, 0x74);
        uint32_t r = CALL(Range_MoveFlagPtr, b, b, a);
        CALL(Range_DestroyObjects, r, FIELD(uint32_t, self, 0x74));
        FIELD(uint32_t, self, 0x74) = r;
        {
            uint32_t p = FIELD(uint32_t, self, 0x70);
            while (p != r) {
                CALL(Obj_ScalarDelete_40f0a0, p, 0);
                p += 8;
            }
        }
        CALL(sub_54a2d0, FIELD(uint32_t, self, 0x70));
        FIELD(uint32_t, self, 0x70) = 0;
        FIELD(uint32_t, self, 0x74) = 0;
        FIELD(uint32_t, self, 0x78) = 0;
    }
    CALL(sub_549630, self + 0x10);
    return CALL(sub_45cfe0, self);
}
