#include "../decomp.h"

typedef struct ShRef_54b390 ShRef_54b390;
struct ShRef_54b390 {
    uint32_t vtbl;          /* 0x00 */
    uint32_t *obj;          /* 0x04 */
    ShRef_54b390 *next;     /* 0x08 */
    ShRef_54b390 *prev;     /* 0x0c */
};
_Static_assert(offsetof(ShRef_54b390, obj) == 4 && offsetof(ShRef_54b390, next) == 8 && offsetof(ShRef_54b390, prev) == 0xc, "ShRef_54b390");

/* initializer: resets flags, assigns a shared-ref (passed by value) to self+0x14, calls a virtual method, then releases the by-value copy */
GAME_FN(0x54b390, THISCALL, void, sub_54b390, (uint8_t *self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t p5, uint32_t p6)) {
    ShRef_54b390 L;
    ShRef_54b390 *dst;
    L.vtbl = a0;
    L.obj = (uint32_t *)a1;
    L.next = (ShRef_54b390 *)a2;
    L.prev = (ShRef_54b390 *)a3;

    FIELD(uint8_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x11) = 1;
    CALL_THIS(0x54b5c0, self, 1);

    dst = (ShRef_54b390 *)(self + 0x14);
    if (dst != &L) {
        CALL_THIS(((uint32_t *)dst->vtbl)[1], dst);
        if (L.next != NULL) {
            dst->next = &L;
            dst->prev = L.prev;
            L.prev->next = dst;
            L.prev = dst;
        }
        dst->obj = L.obj;
    }
    FIELD(uint32_t, self, 4) = p5;
    FIELD(uint32_t, self, 8) = p6;
    {
        uint32_t *o = FIELD(uint32_t *, self, 0x18);
        CALL_THIS(((uint32_t *)o[0])[0x38 / 4], o, (uint32_t)(self + 0x3c), (uint32_t)(self + 0x38));
    }
    L.vtbl = 0x5da700;
    if (L.next != NULL) {
        if (L.next == &L) {
            if (L.obj != NULL) {
                CALL_THIS(((uint32_t *)L.obj[0])[0], L.obj, 1);
                return;
            }
        } else {
            L.next->prev = L.prev;
            L.prev->next = L.next;
        }
    }
}
