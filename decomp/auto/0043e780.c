#include "../decomp.h"

typedef struct SharedRef_43e780 SharedRef_43e780;
struct SharedRef_43e780 {
    uint32_t vtbl;          /* 0x00 */
    void *obj;              /* 0x04 */
    SharedRef_43e780 *next; /* 0x08 */
    SharedRef_43e780 *prev; /* 0x0c */
};
_Static_assert(offsetof(SharedRef_43e780, vtbl) == 0 &&
               offsetof(SharedRef_43e780, obj) == 4 &&
               offsetof(SharedRef_43e780, next) == 8 &&
               offsetof(SharedRef_43e780, prev) == 0xc, "SharedRef_43e780");

static void SharedRef_ReleaseLocal_43e780(SharedRef_43e780 *r)
{
    r->vtbl = 0x5daa58;
    if (r->next != NULL) {
        if (r->next == r) {
            if (r->obj != NULL) {
                CALL_THIS((*(uint32_t **)r->obj)[9], r->obj, 1);
            }
        } else {
            r->next->prev = r->prev;
            r->prev->next = r->next;
        }
    }
}

/* updates a counter and flag on this using predicates queried from a referenced object */
GAME_FN(0x43e780, THISCALL, uint32_t, sub_43e780, (uint8_t *self))
{
    int32_t n;
    if ((CALL_THIS((*(uint32_t **)self)[0x2c / 4], self) & 0xff) == 0) {
        n = 0;
    } else {
        uint32_t t = (uint32_t)*(int32_t *)(self + 0x28) + 1u;
        n = (int32_t)t;
        if (n > 0xff) n = 0xff;
    }
    *(int32_t *)(self + 0x28) = n;
    if (n == 0) {
        SharedRef_43e780 *r = (SharedRef_43e780 *)((uint8_t *)guest_frame() + 0x18);
        uint32_t tmp = CALL_THIS((*(uint32_t **)self)[0x24 / 4], self, r);
        uint8_t *obj = *(uint8_t **)(tmp + 4);
        uint32_t b = CALL_THIS((*(uint32_t **)obj)[0x0c / 4], obj);
        SharedRef_ReleaseLocal_43e780(r);
        if ((b & 0xff) == 0) *(uint8_t *)(self + 0x25) = 0;
        return 0;
    }
    {
        SharedRef_43e780 *r = (SharedRef_43e780 *)((uint8_t *)guest_frame() + 0x08);
        uint32_t tmp = CALL_THIS((*(uint32_t **)self)[0x24 / 4], self, r);
        uint8_t *obj = *(uint8_t **)(tmp + 4);
        uint32_t bl = CALL_THIS((*(uint32_t **)obj)[0x2c / 4], obj);
        SharedRef_ReleaseLocal_43e780(r);
        if ((bl & 0xff) != 0) *(uint8_t *)(self + 0x25) = 1;
        if (*(uint8_t *)(self + 0x25) != 0) {
            tmp = CALL_THIS((*(uint32_t **)self)[0x24 / 4], self, r);
            obj = *(uint8_t **)(tmp + 4);
            bl = CALL_THIS((*(uint32_t **)obj)[0x38 / 4], obj);
            SharedRef_ReleaseLocal_43e780(r);
            if ((bl & 0xff) != 0) {
                *(uint8_t *)(self + 0x25) = 0;
                CALL_THIS(0x43e5e0, self);
            }
        }
        tmp = CALL_THIS((*(uint32_t **)self)[0x24 / 4], self, r);
        obj = *(uint8_t **)(tmp + 4);
        CALL_THIS((*(uint32_t **)obj)[0x18 / 4], obj);
        SharedRef_ReleaseLocal_43e780(r);
        return 1;
    }
}
