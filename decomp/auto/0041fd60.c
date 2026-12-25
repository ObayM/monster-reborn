#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;       /* 0x00 */
    void **obj;        /* 0x04 */
    SharedRef *next;   /* 0x08 */
    SharedRef *prev;   /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0x00 &&
               offsetof(SharedRef, obj) == 0x04 &&
               offsetof(SharedRef, next) == 0x08 &&
               offsetof(SharedRef, prev) == 0x0c, "SharedRef");

typedef struct RefContainer {
    uint32_t reserved0; /* 0x00 */
    uint32_t reserved4; /* 0x04 */
    SharedRef *begin;   /* 0x08 */
    SharedRef *end;     /* 0x0c */
} RefContainer;
_Static_assert(offsetof(RefContainer, begin) == 0x08 &&
               offsetof(RefContainer, end) == 0x0c, "RefContainer");

/* If no existing entry matches the target, allocates one and inserts a shared reference */
GAME_FN(0x41fd60, THISCALL, uint32_t, ChainMarks_Add,
        (RefContainer *self, uint32_t param_2, uint32_t param_3, uint32_t param_4)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t target = param_4;
    SharedRef *it = self->begin;
    SharedRef *end = self->end;

    while (it != end) {
        if (FIELD(uint32_t, it->obj, 0x14) == target) {
            return ((uint32_t)it) & 0xFFFFFF00u;
        }
        it = (SharedRef *)((uint8_t *)it + 0x10);
    }

    uint32_t packed16 = ((((param_3 & 0x1Fu) | 0xC000u) << 1) | (param_2 & 1u)) & 0xFFFFu;
    FIELD(uint16_t, frame, 0x34) = (uint16_t)packed16;

    uint32_t alloc = CALL(Mem_Alloc, 0x1c);
    FIELD(uint32_t, frame, 0x30) = alloc;

    uint32_t new_obj = 0;
    if (alloc != 0) {
        new_obj = CALL(ChainMark_Construct, alloc, frame + 0x34, target);
    }

    SharedRef *local = (SharedRef *)(frame + 0x0c);
    local->obj = (void **)0;
    local->vtbl = (void **)ADDR(EffectRef_Vtable);
    local->prev = (SharedRef *)0;
    local->next = (SharedRef *)0;

    CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), local);

    if (new_obj != 0) {
        local->obj = (void **)new_obj;
        local->prev = local;
        local->next = local;
    }

    CALL(Vector_InsertEffectRefs, (uint32_t)((uint8_t *)self + 4), self->end, 1, local);

    local->vtbl = (void **)ADDR(EffectRef_Vtable);

    uint32_t ret_eax;
    SharedRef *next = local->next;
    if (next == NULL) {
        ret_eax = 0;
    } else if (next == local) {
        void **obj = local->obj;
        if (obj == NULL) {
            ret_eax = (uint32_t)local;
        } else {
            ret_eax = CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
        }
    } else {
        SharedRef *prev = local->prev;
        next->prev = prev;
        prev = local->prev;
        SharedRef *next2 = local->next;
        prev->next = next2;
        ret_eax = (uint32_t)prev;
    }

    return (ret_eax & 0xFFFFFF00u) | 1u;
}
