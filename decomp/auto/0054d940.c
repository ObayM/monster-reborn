#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl;       /* 0x00 */
    uint32_t obj;        /* 0x04 */
    SharedRef *next;     /* 0x08 */
    SharedRef *prev;     /* 0x0c */
};
_Static_assert(offsetof(SharedRef, obj) == 4 &&
               offsetof(SharedRef, next) == 8 &&
               offsetof(SharedRef, prev) == 0xc, "SharedRef");

/* constructs a shared-reference node at the supplied storage and links it with the temporary sentinel */
GAME_FN(0x54d940, THISCALL, uint32_t, SharedRef_BuildInto_54d940, (uint32_t self, uint32_t outAddr)) {
    uint32_t a = ORIG_STACK(uint32_t, 0x4);
    uint32_t b = ORIG_STACK(uint32_t, 0x8);
    uint32_t flag = 0;
    SharedRef sentinel;
    SharedRef *out = (SharedRef *)outAddr;
    SharedRef *next;
    uint32_t obj;

    obj = CALL_CDECL(0x54d760);
    sentinel.obj = obj;
    sentinel.vtbl = 0x5da700;
    sentinel.prev = &sentinel;
    sentinel.next = &sentinel;

    CALL_THIS(*(uint32_t *)(*(uint32_t *)self + 0x38), self, (uint32_t)&b, (uint32_t)&a);

    obj = sentinel.obj;
    CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 0x68), obj, b, a, 0);

    obj = sentinel.obj;
    CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 0xc), obj, self, 0, 0, 0, 0, 0);

    next = sentinel.next;
    out->vtbl = 0x5da700;
    if (next != (SharedRef *)0) {
        SharedRef *prev;
        out->next = &sentinel;
        prev = sentinel.prev;
        out->prev = prev;
        prev->next = out;
        next = sentinel.next;
        sentinel.prev = out;
    } else {
        out->next = (SharedRef *)0;
        out->prev = (SharedRef *)0;
    }

    obj = sentinel.obj;
    flag = 1;
    out->obj = obj;
    sentinel.vtbl = 0x5da700;

    if (next == (SharedRef *)0) {
        return (uint32_t)out;
    }
    if (next == &sentinel) {
        if (obj != 0) {
            CALL_THIS(*(uint32_t *)obj, obj, 1);
        }
        return (uint32_t)out;
    }

    {
        SharedRef *ecx = sentinel.prev;
        next->prev = ecx;
        SharedRef *edx = sentinel.prev;
        SharedRef *eax = sentinel.next;
        edx->next = eax;
    }
    return (uint32_t)out;
}
