#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;        /* 0x00 */
    void **obj;         /* 0x04 */
    SharedRef *next;    /* 0x08 */
    SharedRef *prev;    /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0x00 &&
               offsetof(SharedRef, obj) == 0x04 &&
               offsetof(SharedRef, next) == 0x08 &&
               offsetof(SharedRef, prev) == 0x0c &&
               sizeof(SharedRef) == 0x10, "SharedRef");

typedef struct RefContainer {
    uint32_t reserved0; /* 0x00 */
    uint32_t reserved4; /* 0x04 */
    SharedRef *begin;   /* 0x08 */
    SharedRef *end;     /* 0x0c */
} RefContainer;
_Static_assert(offsetof(RefContainer, begin) == 0x08 &&
               offsetof(RefContainer, end) == 0x0c, "RefContainer");

/* If no existing entry matches the target, allocates one and inserts a shared reference */
GAME_FN(0x41fd60, THISCALL, uint32_t, RefContainer_InsertIfMissing_41fd60,
        (RefContainer *self, uint32_t param_2, uint32_t param_3, uint32_t param_4)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    volatile SharedRef *local = (volatile SharedRef *)(frame + 0x0c);
    uint32_t target = param_4;
    SharedRef *it = self->begin;

    while (it != self->end) {
        if (FIELD(uint32_t, it->obj, 0x14) == target) {
            return (uint32_t)(uintptr_t)it & 0xffffff00u;
        }
        it++;
    }

    uint32_t packed16 = ((((param_3 & 0x1Fu) | 0xC000u) << 1) | (param_2 & 1u)) & 0xFFFFu;
    *(volatile uint16_t *)(frame + 0x34) = (uint16_t)packed16;

    uint32_t alloc = CALL_CDECL(0x54a1d0, 0x1c);
    *(volatile uint32_t *)(frame + 0x30) = alloc;
    uint32_t new_obj;

    if (alloc == 0) {
        new_obj = 0;
    } else {
        new_obj = CALL_THIS(0x41f5c0, alloc, (void *)(frame + 0x34), target);
    }

    local->obj = (void **)0;
    local->vtbl = (void **)0x5da438u;
    local->prev = (SharedRef *)0;
    local->next = (SharedRef *)0;

    CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), (void *)local);

    if (new_obj != 0) {
        local->obj = (void **)new_obj;
        local->prev = (SharedRef *)local;
        local->next = (SharedRef *)local;
    }

    CALL_THIS(0x40c570, (uint32_t)((uint8_t *)self + 4), self->end, 1, (void *)local);

    local->vtbl = (void **)0x5da438u;

    SharedRef *next = local->next;
    if (next == NULL) {
        return 1;
    }
    if (next == (SharedRef *)local) {
        void **obj = local->obj;
        if (obj == NULL) {
            uint32_t v = (uint32_t)(uintptr_t)local;
            return (v & 0xffffff00u) | 1u;
        }
        uint32_t dret = CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
        return (dret & 0xffffff00u) | 1u;
    }
    next->prev = (SharedRef *)local->prev;
    SharedRef *prev = (SharedRef *)local->prev;
    prev->next = next;
    uint32_t ret = (uint32_t)(uintptr_t)prev;
    return (ret & 0xffffff00u) | 1u;
}
