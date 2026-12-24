#include "../decomp.h"

/* allocates a RECT, wraps it in an intrusive shared ref, registers it at this+0x3c, then releases the local ref */
typedef struct SharedRef_4a6fd0 SharedRef_4a6fd0;
struct SharedRef_4a6fd0 {
    uint32_t volatile vtbl;          /* 0x00 */
    void *volatile obj;              /* 0x04 */
    SharedRef_4a6fd0 *volatile next; /* 0x08 */
    SharedRef_4a6fd0 *volatile prev; /* 0x0c */
};
_Static_assert(offsetof(SharedRef_4a6fd0, vtbl) == 0 &&
               offsetof(SharedRef_4a6fd0, obj) == 4 &&
               offsetof(SharedRef_4a6fd0, next) == 8 &&
               offsetof(SharedRef_4a6fd0, prev) == 0xc, "SharedRef_4a6fd0");

GAME_FN(0x4a6fd0, THISCALL, void, sub_4a6fd0, (uint8_t *self, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    SharedRef_4a6fd0 A;
    SharedRef_4a6fd0 B;

    A.obj = (void *)CALL_CDECL(0x54a1d0, 0x10);
    A.vtbl = 0x5dc6c8u;
    A.prev = &A;
    A.next = &A;

    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), A.obj, p1, p2, p3, p4);

    B.vtbl = 0x5dc6c8u;
    if (A.next) {
        B.next = &A;
        B.prev = A.prev;
        A.prev->next = &B;
        A.prev = &B;
    } else {
        B.next = 0;
        B.prev = 0;
    }
    B.obj = A.obj;

    CALL_THIS(0x4a7a90, self + 0x3c, B.vtbl, B.obj, B.next, B.prev);

    SharedRef_4a6fd0 *next = A.next;
    A.vtbl = 0x5dc6c8u;
    if (next) {
        if (next == &A) {
            CALL_CDECL(0x54a2d0, A.obj);
            return;
        }
        SharedRef_4a6fd0 *prev = A.prev;
        next->prev = prev;
        prev = A.prev;
        next = A.next;
        prev->next = next;
    }
}
