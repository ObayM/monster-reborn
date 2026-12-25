#include "../types/screen_object.h"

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
