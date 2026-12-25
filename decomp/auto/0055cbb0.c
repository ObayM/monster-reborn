#include "../decomp.h"

typedef struct SharedSlotRef SharedSlotRef;
struct SharedSlotRef {
    uint32_t *vtbl;        /* 0x00 */
    void *obj;             /* 0x04 */
    SharedSlotRef *next;   /* 0x08 */
    SharedSlotRef *prev;   /* 0x0c */
    uint32_t value;        /* 0x10 */
};
_Static_assert(offsetof(SharedSlotRef, obj) == 0x04 &&
               offsetof(SharedSlotRef, next) == 0x08 &&
               offsetof(SharedSlotRef, prev) == 0x0c &&
               offsetof(SharedSlotRef, value) == 0x10, "SharedSlotRef");

typedef struct SlotArrayOwner SlotArrayOwner;
struct SlotArrayOwner {
    uint8_t pad_00[0x48];
    uint8_t *begin;        /* 0x48 */
    uint8_t *end;          /* 0x4c */
    uint8_t pad_50[0x0c];
    uint32_t count;        /* 0x5c */
};
_Static_assert(offsetof(SlotArrayOwner, begin) == 0x48 &&
               offsetof(SlotArrayOwner, end) == 0x4c &&
               offsetof(SlotArrayOwner, count) == 0x5c, "SlotArrayOwner");

/* Inserts a shared-reference slot into the owner's circular slot storage. */
GAME_FN(0x55cbb0, THISCALL, void, SceneStack_AddHistory, (SlotArrayOwner *self, uint32_t value)) {
    SharedSlotRef temp;
    temp.vtbl = (uint32_t *)ADDR(SceneRef_Vtable);
    temp.obj = NULL;
    temp.next = NULL;
    temp.prev = NULL;
    temp.value = value;

    if (self->count != 0) {
        uint32_t end_val = (uint32_t)self->end;
        uint32_t begin_val = (uint32_t)self->begin;
        if (end_val != begin_val) {
            uint32_t next_val = end_val + 0x14;
            if (next_val == begin_val) {
                self->end = (uint8_t *)next_val;
                *(uint32_t *)((uint8_t *)guest_frame() + 0x34) = end_val;
                if (end_val != 0) {
                    CALL(SceneEntry_CopyConstruct, (uint8_t *)end_val, &temp);
                }
                CALL(Deque_AddBlock, (uint8_t *)self + 0x30);
                goto common;
            } else {
                *(uint32_t *)((uint8_t *)guest_frame() + 0x34) = end_val;
                self->end = (uint8_t *)next_val;
                if (end_val != 0) {
                    CALL(SceneRef_Copy, (uint8_t *)end_val, &temp);
                    FIELD(uint32_t, (uint8_t *)end_val, 0x10) = temp.value;
                }
                goto common;
            }
        }
    }

    CALL(Deque_AddBlock, (uint8_t *)self + 0x30);
    {
        uint32_t old_end = (uint32_t)self->end;
        self->end = (uint8_t *)(old_end + 0x14);
        CALL(SceneEntry_Copy, (uint8_t *)old_end, &temp);
    }

common:
    self->count = self->count + 1;
    temp.vtbl = (uint32_t *)ADDR(SceneRef_Vtable);
    if (temp.next != NULL) {
        if (temp.next == &temp) {
            if (temp.obj != NULL) {
                CALL_THIS(((uint32_t *)(*(void **)temp.obj))[7], temp.obj, 1);
                return;
            }
        } else {
            temp.next->prev = temp.prev;
            temp.prev->next = temp.next;
        }
    }
}
