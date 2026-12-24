#include "../decomp.h"

/* constructor-like setup that installs two vtables and releases the shared subobject at offset 0x10 */
typedef struct Node464450 Node464450;
struct Node464450 {
    uint32_t vtbl;      /* 0x00 */
    uint8_t pad04[0x0c];
    uint32_t vtbl2;     /* 0x10 */
    uint32_t obj;       /* 0x14 */
    uint32_t next;      /* 0x18 */
    uint32_t prev;      /* 0x1c */
    uint8_t pad20[0x28];
    uint32_t field48;   /* 0x48 */
};
_Static_assert(offsetof(Node464450, vtbl) == 0x00 &&
               offsetof(Node464450, vtbl2) == 0x10 &&
               offsetof(Node464450, obj) == 0x14 &&
               offsetof(Node464450, next) == 0x18 &&
               offsetof(Node464450, prev) == 0x1c &&
               offsetof(Node464450, field48) == 0x48, "Node464450");

GAME_FN(0x464450, THISCALL, void, sub_464450_464450, (Node464450 *self)) {
    self->vtbl = 0x5db810;
    CALL_THIS(0x4a9db0, (uint32_t *)((uint8_t *)self + 0x48));
    self->vtbl2 = 0x5db7e4;

    uint32_t n = self->next;
    if (n != 0) {
        if (n == (uint32_t)(uintptr_t)&self->vtbl2) {
            uint32_t obj = self->obj;
            if (obj != 0) {
                uint32_t vtbl = *(uint32_t *)(uintptr_t)obj;
                uint32_t fn = *(uint32_t *)(uintptr_t)vtbl;
                CALL_THIS(fn, (void *)(uintptr_t)obj, 1);
            }
        } else {
            uint32_t ecx = self->prev;
            FIELD(uint32_t, (void *)(uintptr_t)n, 0xc) = ecx;
            uint32_t edx = self->prev;
            uint32_t eax = self->next;
            FIELD(uint32_t, (void *)(uintptr_t)edx, 0x8) = eax;
        }
        self->prev = 0;
        self->next = 0;
    }
    self->obj = 0;
    self->vtbl2 = 0x5da448;
    CALL_THIS(0x45cfe0, (uint32_t *)self);
}
