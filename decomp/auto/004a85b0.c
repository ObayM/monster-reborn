#include "../types/rect_list.h"

/* clears a shared array's ring and installs a fresh buffer of count elements of elemsz bytes */
static void SharedArray_Init(SharedArray *arr, uint32_t bytes, uint32_t count, uint32_t elemsz) {
    arr->prev = NULL;
    arr->next = NULL;
    uint32_t data = CALL(Mem_Alloc, bytes);
    /* the original re-reads next here; Mem_Alloc could have written it */
    if (arr->next != NULL) {
        if (arr->next == arr) {
            CALL(Mem_Free, arr->data);
        } else {
            arr->next->prev = arr->prev;
            arr->prev->next = arr->next;
        }
        arr->prev = NULL;
        arr->next = NULL;
    }
    arr->data = NULL;
    arr->count = 0;
    if (data != 0) {
        arr->data = (uint8_t *)data;
        arr->stride = elemsz;
        arr->prev = arr;
        arr->next = arr;
        arr->count = count;
    }
}

GAME_FN(0x4a85b0, THISCALL, void, RectList_Reserve, (RectList *self, uint32_t n)) {
    uint32_t count = n + 1;
    SharedArray_Init(&self->work, count << 4, count, 0x10);
    SharedArray_Init(&self->scores, count * 4, count, 4);
    self->merge_count = n;
}
