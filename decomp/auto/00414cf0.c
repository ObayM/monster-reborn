#include "../decomp.h"

/* advances a frame counter, lazily initializes a global display slot, and signals progress handles */
typedef struct GenSlot GenSlot;
struct GenSlot {
    uint32_t vtbl;  /* 0x00 */
    uint32_t obj;   /* 0x04 */
    GenSlot *next;  /* 0x08 */
    GenSlot *prev;  /* 0x0c */
};
_Static_assert(offsetof(GenSlot, vtbl) == 0 && offsetof(GenSlot, obj) == 4 &&
               offsetof(GenSlot, next) == 8 && offsetof(GenSlot, prev) == 0xc, "GenSlot");

typedef struct GenCtx GenCtx;
struct GenCtx {
    uint8_t pad[0x10];
    uint32_t state;    /* 0x10 */
    uint32_t counter;  /* 0x14 */
};
_Static_assert(offsetof(GenCtx, state) == 0x10 && offsetof(GenCtx, counter) == 0x14, "GenCtx");

GAME_FN(0x414cf0, THISCALL, uint32_t, sub_414cf0, (GenCtx *self)) {
    if (self->counter == 0) {
        CALL_CDECL(0x5c03d0, 0x1000000b, 0);
    }
    self->counter = self->counter + 4;

    {
        uint32_t base = GAME_VAR(uint32_t, 0x5f2fb8);
        GenSlot *slot = (GenSlot *)(uintptr_t)(base + 0x3b0);
        if (slot->obj == 0) {
            uint32_t obj = CALL_CDECL(0x54d760);
            uint32_t vtbl = slot->vtbl;
            CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 4), slot);
            if (obj != 0) {
                slot->obj = obj;
                slot->prev = slot;
                slot->next = slot;
            }
            uint32_t o = slot->obj;
            uint32_t ovt = *(uint32_t *)(uintptr_t)o;
            CALL_THIS(*(uint32_t *)(uintptr_t)(ovt + 0x68), o, 0x320, 0x258, 0);
            o = slot->obj;
            FIELD(uint8_t, (void *)(uintptr_t)o, 0x7a) = 1;
        }
    }

    uint32_t handle = 0x1000002d + (self->state != 0 ? 0x37 : 0);
    uint32_t cur = self->counter;
    if (cur == 0x60) {
        CALL_CDECL(0x5c03d0, handle, 0);
    }
    cur = self->counter;
    if ((int32_t)cur > 0x160 && (int32_t)cur < 0x10000) {
        uint32_t r = CALL_CDECL(0x5c0490, handle);
        if ((uint8_t)r != 0) {
            self->counter = 0x10000;
        }
        return r;
    }
    return cur;
}
