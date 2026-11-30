#include "../decomp.h"

typedef struct Ref462430 Ref462430;
struct Ref462430 {
    uint32_t vtbl;      /* 0x00 */
    uint32_t obj;       /* 0x04 */
    Ref462430 *next;    /* 0x08 */
    Ref462430 *prev;    /* 0x0c */
};
_Static_assert(offsetof(Ref462430, obj) == 4 && offsetof(Ref462430, next) == 8 && offsetof(Ref462430, prev) == 0xc, "Ref462430");

/* builds a "Mege/y/" path string and passes it to the member at this+0x10, stores time split into sec/ms, then calls vtable slot 8 with a by-value shared ref */
GAME_FN(0x462430, THISCALL, void, sub_462430_462430, (uint32_t self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)) {
    uint32_t A[4], B[4], tmp[4];
    uint8_t dummy;
    Ref462430 r, T;
    uint32_t ebp, eax;
    uint32_t edi = self + 0x10;

    ebp = CALL_THIS(0x40e960, (uint32_t)A, a1, (uint32_t)&a1);
    eax = CALL_THIS(0x40e960, (uint32_t)B, 0x5eb5e0, (uint32_t)&dummy);
    CALL_THIS(0x40eed0, (uint32_t)tmp, (uint32_t)tmp, eax, ebp);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, edi, 0), 0), edi, tmp[0], tmp[1], tmp[2], tmp[3]);
    CALL_THIS(0x402850, (uint32_t)B, 1);
    CALL_THIS(0x402850, (uint32_t)A, 1);

    {
        int32_t v = FIELD(int32_t, FIELD(uint32_t, self, 0x18), 4);
        FIELD(int32_t, self, 0xac) = v / 1000;
        v = FIELD(int32_t, FIELD(uint32_t, self, 0x18), 4);
        FIELD(int32_t, self, 0xb4) = v % 1000;
    }

    r.vtbl = a2;
    r.obj = a3;
    r.next = (Ref462430 *)a4;
    r.prev = (Ref462430 *)a5;

    T.vtbl = 0x5db008;
    if (r.next != NULL) {
        T.next = &r;
        T.prev = r.prev;
        r.prev->next = &T;
        r.prev = &T;
    } else {
        T.next = NULL;
        T.prev = NULL;
    }
    T.obj = r.obj;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 0x20), self,
              T.vtbl, T.obj, (uint32_t)T.next, (uint32_t)T.prev);

    r.vtbl = 0x5db008;
    if (r.next != NULL) {
        if (r.next == &r) {
            if (r.obj != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, r.obj, 0), 0x24), r.obj, 1);
            }
        } else {
            r.next->prev = r.prev;
            r.prev->next = r.next;
        }
    }
}
