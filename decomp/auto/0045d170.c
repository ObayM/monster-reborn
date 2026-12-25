#include "../decomp.h"

/* gathers active objects from the global list whose flags match the mask, sorts them, and calls virtual method 3 on each */
GAME_FN(0x45d170, CDECLCALL, void, ScreenObject_DrawAll, (uint32_t arg, uint32_t mask)) {
    uint32_t *begin = GAME_VAR(uint32_t *, ADDR(ScreenObject_SortFirst));
    uint32_t *end = GAME_VAR(uint32_t *, ADDR(ScreenObject_SortLast));
    uint32_t count = ScreenObject_Count;
    uint32_t size;
    uint32_t *out;
    int32_t n;

    size = begin ? (uint32_t)(((int32_t)end - (int32_t)begin) >> 2) : 0;
    if (size < count) {
        uint32_t *val_slot = (uint32_t *)((uint8_t *)guest_frame() + 0x10);
        *val_slot = 0;
        size = begin ? (uint32_t)(((int32_t)end - (int32_t)begin) >> 2) : 0;
        if (size < count) {
            uint32_t sz = CALL(Vector_Size, ADDR(ScreenObject_SortList));
            CALL(Vector_InsertN32, ADDR(ScreenObject_SortList), end, count - sz, val_slot);
        } else {
            uint32_t sz = CALL(Vector_Size, ADDR(ScreenObject_SortList));
            if (count < sz) {
                CALL(Vector_EraseTail32, ADDR(ScreenObject_SortList), GAME_VAR(uint32_t *, ADDR(ScreenObject_SortFirst)) + count, GAME_VAR(uint32_t *, ADDR(ScreenObject_SortLast)));
            }
        }
        begin = GAME_VAR(uint32_t *, ADDR(ScreenObject_SortFirst));
    }

    out = begin;
    n = 0;
    {
        uint32_t *iter_slot = (uint32_t *)((uint8_t *)guest_frame() + 0x0c);
        *iter_slot = *GAME_VAR(uint32_t *, ADDR(ScreenObject_SetHead));
        while (*iter_slot != (uint32_t)GAME_VAR(uint32_t *, ADDR(ScreenObject_SetHead))) {
            uint32_t iter = *iter_slot;
            uint32_t node = *(uint32_t *)(iter + 0x0c);
            if (*(uint8_t *)(node + 0x04) != 0 && (*(uint32_t *)(node + 0x08) & mask) != 0) {
                *out = node;
                n++;
                out++;
            }
            CALL(ObjectSet_NextNode, iter_slot);
        }
    }

    CALL(Qsort_Sort, begin, (uint32_t)n, 4, AT_ScreenObject_CompareLayer);

    if (n > 0) {
        uint32_t *p = begin;
        do {
            uint32_t obj = *p;
            CALL_THIS(((uint32_t *)*(uint32_t *)obj)[3], obj, arg);
            p++;
            n--;
        } while (n != 0);
    }
}
