/* Base of everything on screen, global update and draw */
#include "../types/screen_object.h"

GAME_FN(0x45ce30, CDECLCALL, uint32_t, ScreenObject_StaticInit, (void)) {
    CALL(ScreenObject_ConstructSet);
    return CALL(ScreenObject_RegisterSetExit);
}

/* calls ObjectSet_Construct with two adjacent uninitialized stack bytes as output pointers */
GAME_FN(0x45ce40, CDECLCALL, uint32_t, ScreenObject_ConstructSet, (void)) {
    uint8_t buf[2];
    buf[0] = ORIG_STACK(uint8_t, 0x2);
    buf[1] = ORIG_STACK(uint8_t, 0x3);
    return CALL(ObjectSet_Construct, (void *)ADDR(ScreenObject_Set), &buf[1], &buf[0]);
}

/* registers ScreenObject_DestructSet to run at exit */
GAME_FN(0x45ce60, CDECLCALL, uint32_t, ScreenObject_RegisterSetExit, (void)) {
    return CALL(Exit_Register, AT_ScreenObject_DestructSet);
}

/* one-shot guarded cleanup of the global screen object set and its nil node */
GAME_FN(0x45ce70, CDECLCALL, void, ScreenObject_DestructSet, (void)) {
    uint8_t guard = ScreenObject_SetGuard;
    if (guard & 1) return;
    ScreenObject_SetGuard = guard | 1;

    /* the set's address sits on the original's stack frame, CritSec_Enter and Leave take it from there */
    uint32_t *set = (uint32_t *)((uint8_t *)guest_frame() - 4);
    *set = ADDR(ScreenObject_Set);

    uint32_t head = ScreenObject_SetHead;
    CALL(ObjectSet_EraseRange, ADDR(ScreenObject_Set), set, *(uint32_t *)head, head);
    CALL(Mem_Free, ScreenObject_SetHead);
    ScreenObject_SetHead = 0;
    ScreenObject_Count = 0;
    CALL(CritSec_Enter, set);

    uint32_t users = ObjectSet_NilUsers - 1;
    ObjectSet_NilUsers = users;
    if (users == 0) {
        CALL(Mem_Free, ObjectSet_Nil);
        ObjectSet_Nil = 0;
    }
    CALL_THIS(AT_CritSec_Leave, set);
}

/* builds the sort list, then registers its one-shot cleanup */
GAME_FN(0x45cf00, THISCALL, uint32_t, ScreenObject_InitSortList, (void *self)) {
    CALL(ScreenObject_ConstructSortList, self);
    return CALL_THIS(AT_ScreenObject_RegisterSortListExit, self);
}

/* stashes the high byte of this as the sort list's tag and empties it */
GAME_FN(0x45cf10, THISCALL, void, ScreenObject_ConstructSortList, (void *self)) {
    ScreenObject_SortList = (uint8_t)((uintptr_t)self >> 24);
    ScreenObject_SortFirst = 0;
    ScreenObject_SortLast = 0;
    ScreenObject_SortEnd = 0;
}

/* the sort list's exit handler, registered with the C library's atexit */
GAME_FN(0x45cf30, CDECLCALL, uint32_t, ScreenObject_RegisterSortListExit, (void)) {
    return CALL(Exit_Register, (uint32_t)AT_ScreenObject_DestructSortList);
}

/* one-shot cleanup of the sort list */
GAME_FN(0x45cf40, CDECLCALL, void, ScreenObject_DestructSortList, (void)) {
    uint8_t guard = ScreenObject_SortListGuard;
    if (guard & 1) return;
    ScreenObject_SortListGuard = guard | 1;

    CALL(Mem_Free, ScreenObject_SortFirst);
    ScreenObject_SortFirst = 0;
    ScreenObject_SortLast = 0;
    ScreenObject_SortEnd = 0;
}

/* constructor: fills the header and inserts the object's address into the global set */
GAME_FN(0x45cf80, THISCALL, ScreenObject *, ScreenObject_Construct, (ScreenObject *self, uint32_t groups)) {
    self->vtbl = ADDR(ScreenObject_Vtable);
    self->active = 1;
    self->groups = groups;
    self->layer = 0;

    uint32_t key = (uint32_t)self;
    uint32_t inserted[2];
    CALL(ObjectSet_Insert, ADDR(ScreenObject_Set), inserted, &key);
    return self;
}

/* deleting destructor: runs the destructor body, frees the object when flag bit 0 is set, returns this */
GAME_FN(0x45cfc0, THISCALL, uint32_t, ScreenObject_Delete, (uint32_t *self, uint8_t flags)) {
    CALL(ScreenObject_Destruct, self);
    if (flags & 1) CALL(Mem_Free, self);
    return (uint32_t)self;
}

/* sets the vtable and erases the object's entry from the global set */
GAME_FN(0x45cfe0, THISCALL, uint32_t, ScreenObject_Destruct, (uint32_t *self)) {
    *self = ADDR(ScreenObject_Vtable);

    uint32_t key = (uint32_t)self;
    uint32_t end = CALL(ObjectSet_UpperBound, ADDR(ScreenObject_Set), &key);
    uint32_t begin = CALL(ObjectSet_LowerBound, ADDR(ScreenObject_Set), &key);

    uint32_t node = begin;
    while (node != end) CALL(ObjectSet_NextNode, &node);

    uint32_t erased;
    return CALL(ObjectSet_EraseRange, ADDR(ScreenObject_Set), &erased, begin, end);
}

/* Updates the active objects in the given groups, lowest layer first. */
GAME_FN(0x45d040, CDECLCALL, void, ScreenObject_UpdateAll, (uint32_t mask)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *iter_slot = (uint32_t *)(frame + 0x8);
    uint32_t *val_slot = (uint32_t *)(frame + 0xc);

    uint32_t begin = ScreenObject_SortFirst;
    uint32_t end = ScreenObject_SortLast;
    uint32_t cap = ScreenObject_Count;
    uint32_t size = begin ? (uint32_t)((int32_t)(end - begin) >> 2) : 0;

    if (size < cap) {
        *val_slot = 0;
        size = begin ? (uint32_t)((int32_t)(end - begin) >> 2) : 0;
        if (size < cap) {
            uint32_t have = CALL(Vector_Size, ADDR(ScreenObject_SortList));
            CALL(Vector_InsertN32, ADDR(ScreenObject_SortList), end, cap - have, val_slot);
        } else {
            uint32_t have = CALL(Vector_Size, ADDR(ScreenObject_SortList));
            if (cap < have)
                CALL(Vector_EraseTail32, ADDR(ScreenObject_SortList), ScreenObject_SortFirst + cap * 4, ScreenObject_SortLast);
        }
        begin = ScreenObject_SortFirst;
    }

    uint32_t *out = (uint32_t *)begin;
    int32_t count = 0;
    uint32_t sentinel = ScreenObject_SetHead;

    *iter_slot = *(uint32_t *)sentinel;
    if (*iter_slot != sentinel) {
        do {
            ScreenObject *obj = (ScreenObject *)((uint32_t *)*iter_slot)[3];
            if (obj->active && (obj->groups & mask) != 0) {
                *out = (uint32_t)obj;
                count++;
                out++;
            }
            CALL(ObjectSet_NextNode, iter_slot);
        } while (*iter_slot != ScreenObject_SetHead);
    }

    CALL(Qsort_Sort, begin, (uint32_t)count, 4, AT_ScreenObject_CompareLayer);

    if (count > 0) {
        uint32_t *slot = (uint32_t *)begin;
        int32_t n = count;
        do {
            ScreenObject *obj = (ScreenObject *)*slot;
            VCALL(obj, SCREEN_OBJECT_UPDATE);
            slot++;
            n--;
        } while (n != 0);
    }
}

/* Returns the difference of the values at offset 0x0c in the two objects' vtables. */
GAME_FN(0x45d150, CDECLCALL, int32_t, ScreenObject_CompareLayer, (ScreenObject *object_a, ScreenObject *object_b)) {
    uint32_t *vtbl_a = (uint32_t *)object_a->vtbl;
    uint32_t *vtbl_b = (uint32_t *)object_b->vtbl;
    return (int32_t)(vtbl_a[3] - vtbl_b[3]);
}

/* Draws every active object whose group flags match the mask, lowest layer first. */
GAME_FN(0x45d170, CDECLCALL, void, ScreenObject_DrawAll, (uint32_t arg, uint32_t mask)) {
    uint32_t *first = GAME_VAR(uint32_t *, ADDR(ScreenObject_SortFirst));
    uint32_t *last = GAME_VAR(uint32_t *, ADDR(ScreenObject_SortLast));
    uint32_t total = ScreenObject_Count;
    uint32_t room = first ? (uint32_t)(((int32_t)last - (int32_t)first) >> 2) : 0;

    if (room < total) {
        uint32_t *zero = (uint32_t *)((uint8_t *)guest_frame() + 0x10);
        *zero = 0;
        room = first ? (uint32_t)(((int32_t)last - (int32_t)first) >> 2) : 0;
        if (room < total) {
            uint32_t have = CALL(Vector_Size, ADDR(ScreenObject_SortList));
            CALL(Vector_InsertN32, ADDR(ScreenObject_SortList), last, total - have, zero);
        } else {
            uint32_t have = CALL(Vector_Size, ADDR(ScreenObject_SortList));
            if (total < have) {
                CALL(Vector_EraseTail32, ADDR(ScreenObject_SortList),
                     GAME_VAR(uint32_t *, ADDR(ScreenObject_SortFirst)) + total,
                     GAME_VAR(uint32_t *, ADDR(ScreenObject_SortLast)));
            }
        }
        first = GAME_VAR(uint32_t *, ADDR(ScreenObject_SortFirst));
    }

    uint32_t *out = first;
    int32_t count = 0;
    uint32_t *iterSlot = (uint32_t *)((uint8_t *)guest_frame() + 0x0c);
    *iterSlot = *GAME_VAR(uint32_t *, ADDR(ScreenObject_SetHead));
    while (*iterSlot != (uint32_t)GAME_VAR(uint32_t *, ADDR(ScreenObject_SetHead))) {
        ScreenObject *obj = *(ScreenObject **)(*iterSlot + 0x0c);
        if (obj->active != 0 && (obj->groups & mask) != 0) {
            *out = (uint32_t)obj;
            count++;
            out++;
        }
        CALL(ObjectSet_NextNode, iterSlot);
    }

    CALL(Qsort_Sort, first, count, 4, AT_ScreenObject_CompareLayer);

    if (count > 0) {
        uint32_t *slot = first;
        do {
            ScreenObject *obj = (ScreenObject *)*slot;
            VCALL(obj, SCREEN_OBJECT_DRAW, arg);
            slot++;
            count--;
        } while (count != 0);
    }
}

/* Builds the object set once and registers its cleanup at exit. */
GAME_FN(0x45d280, CDECLCALL, uint32_t, ObjectList_StaticInit, (void)) {
    CALL(ObjectList_ConstructSet);
    return CALL(ObjectList_RegisterSetExit);
}

/* invokes a method on the global object at ObjectList_Set with two scratch byte pointers */
GAME_FN(0x45d290, CDECLCALL, uint32_t, ObjectList_ConstructSet, (void)) {
    uint8_t slot[4];
    slot[0] = ORIG_STACK(uint8_t, 0);
    slot[1] = ORIG_STACK(uint8_t, 1);
    slot[2] = ORIG_STACK(uint8_t, 2);
    slot[3] = ORIG_STACK(uint8_t, 3);
    return CALL(ObjectList_ConstructSetBody, (uint8_t *)ADDR(ObjectList_Set), &slot[3], &slot[2]);
}

/* registers the teardown of the global set with the C library's atexit */
GAME_FN(0x45d2b0, CDECLCALL, uint32_t, ObjectList_RegisterSetExit, (void)) {
    return CALL(Exit_Register, AT_ObjectList_DestructSet);
}

/* one-shot teardown of the global container at ObjectList_Set, guarded by a flag byte */
GAME_FN(0x45d2c0, CDECLCALL, void, ObjectList_DestructSet, (void)) {
    uint8_t guard = ObjectList_DestructGuard;
    if (guard & 1) return;
    ObjectList_DestructGuard = guard | 1;

    /* the critical section lives in front of the global, so its address goes on the frame for Leave */
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() - 4);
    *slot = ADDR(ObjectList_Set);

    uint32_t node = ObjectList_SetHead;
    CALL(DwordMap_EraseRange, ADDR(ObjectList_Set), slot, *(uint32_t *)node, node);

    node = ObjectList_SetHead;
    CALL(Mem_Free, node);
    ObjectList_SetHead = 0;
    ObjectList_Count = 0;

    CALL(CritSec_Enter, slot);
    if (--ObjectList_NilUsers == 0) {
        CALL(Mem_Free, DwordMap_Nil);
        DwordMap_Nil = 0;
    }
    CALL_THIS(AT_CritSec_Leave, slot);
}
