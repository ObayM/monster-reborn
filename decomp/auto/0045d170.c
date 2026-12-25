#include "../types/screen_object.h"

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
