#include "../decomp.h"

/* releases a shared reference: unlinks from the ring or deletes the sole object, then switches vtables */
typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;     /* 0x00 */
    void **obj;      /* 0x04  object, whose vtable[1] is the deleting destructor */
    SharedRef *next; /* 0x08 */
    SharedRef *prev; /* 0x0c */
};
_Static_assert(offsetof(SharedRef, obj) == 4 && offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x40ea20, THISCALL, void, SharedRef_DestructImage, (SharedRef *self)) {
    uint32_t s = (uint32_t)self;
    *(volatile uint32_t *)(s + 0x00) = ADDR(SharedRef_ImageVtable);
    uint32_t next = *(volatile uint32_t *)(s + 0x08);
    if (next != 0) {
        if (next == s) {
            uint32_t obj = *(volatile uint32_t *)(s + 0x04);
            if (obj != 0) {
                uint32_t vtbl = *(volatile uint32_t *)(obj + 0x00);
                CALL_THIS(*(volatile uint32_t *)(vtbl + 0x04), obj, 1);
            }
        } else {
            uint32_t prev1 = *(volatile uint32_t *)(s + 0x0c);
            *(volatile uint32_t *)(next + 0x0c) = prev1;
            uint32_t prev2 = *(volatile uint32_t *)(s + 0x0c);
            uint32_t next2 = *(volatile uint32_t *)(s + 0x08);
            *(volatile uint32_t *)(prev2 + 0x08) = next2;
        }
        *(volatile uint32_t *)(s + 0x0c) = 0;
        *(volatile uint32_t *)(s + 0x08) = 0;
    }
    *(volatile uint32_t *)(s + 0x04) = 0;
    *(volatile uint32_t *)(s + 0x00) = ADDR(SharedRef_BaseVtable);
}
