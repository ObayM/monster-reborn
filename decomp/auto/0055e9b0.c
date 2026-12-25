#include "../decomp.h"

/* Checks a member string length, conditionally validates and releases an object, copies the member string, and invokes a virtual method with the copy */
typedef struct Obj55e9b0 Obj55e9b0;
struct Obj55e9b0 {
    uint32_t *vtbl;      /* 0x00 */
    uint32_t field4;     /* 0x04 */
    uint8_t  str_alloc;  /* 0x08 */
    uint8_t  pad[3];     /* 0x09 */
    uint32_t str_ptr;    /* 0x0c */
    uint32_t str_len;    /* 0x10 */
    uint32_t str_res;    /* 0x14 */
};
_Static_assert(offsetof(Obj55e9b0, vtbl) == 0x00, "vtbl");
_Static_assert(offsetof(Obj55e9b0, field4) == 0x04, "field4");
_Static_assert(offsetof(Obj55e9b0, str_len) == 0x10, "str_len");

GAME_FN(0x55e9b0, THISCALL, uint32_t, sub_55e9b0, (Obj55e9b0 *self)) {
    if (self->str_len != 0) {
        uint32_t obj = self->field4;
        if (obj == 0) return 1;
        uint32_t flag = 0;
        uint32_t vtbl = *(uint32_t *)obj;
        uint32_t fn = *(uint32_t *)(vtbl + 0x24);
        CALL_STD(fn, obj, (uint32_t)&flag);
        if ((flag & 2) == 0) return 0;
    }

    if (self->field4 != 0) {
        uint32_t obj = self->field4;
        uint32_t vtbl = *(uint32_t *)obj;
        uint32_t fn = *(uint32_t *)(vtbl + 8);
        CALL_STD(fn, obj);
        self->field4 = 0;
    }

    uint8_t alloc = ORIG_STACK(uint8_t, 0xb);
    uint32_t A[4];
    A[1] = 0;
    A[0] = (uint32_t)alloc;
    A[2] = 0;
    A[3] = 0;
    CALL(String_AssignSub, (uint32_t)A, (uint32_t)self + 8, 0, GAME_VAR(uint32_t, String_NoPosition));

    uint8_t a0 = ((uint8_t *)A)[0];
    uint32_t B[4];
    B[0] = (uint32_t)a0;
    B[1] = 0;
    B[2] = 0;
    B[3] = 0;
    CALL(String_AssignSub, (uint32_t)B, (uint32_t)A, 0, GAME_VAR(uint32_t, String_NoPosition));

    uint32_t fn44 = self->vtbl[0x44 / 4];
    uint32_t ret = CALL_THIS(fn44, (uint32_t)self, B[0], B[1], B[2], B[3]);

    uint32_t ptr = A[1];
    if (ptr != 0) {
        uint8_t *refp = (uint8_t *)(ptr - 1);
        uint8_t ref = *refp;
        if (ref != 0 && ref != 0xff) {
            *refp = (uint8_t)(ref - 1);
        } else {
            CALL(Mem_Free, ptr - 1);
        }
    }
    return ret;
}
