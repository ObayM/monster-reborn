#include "../decomp.h"

/* CRT realloc: grows a small-block-heap block in place if it can, otherwise moves it */
GAME_FN(0x5c7124, CDECLCALL, void *, Crt_Realloc, (void *ptr, uint32_t size)) {
    if (ptr == NULL) {
        return (void *)CALL(Crt_Malloc, size);
    }
    if (size == 0) {
        CALL(Crt_Free, ptr);
        return NULL;
    }
    for (;;) {
        uint32_t result = 0;
        if (size <= 0xffffffe0) {
            uint32_t moved;
            CALL(Crt_Lock, 9);
            uint32_t region = CALL(Sbh_FindRegion, (uint32_t)ptr);
            if (region == 0) {
                CALL(Crt_Unlock, 9);
                if (size == 0) size = 1;
                size = (size + 0xf) & 0xfffffff0;
                result = WIN32(HeapReAlloc, Heap_Handle, 0, (uint32_t)ptr, size);
            } else {
                if (size <= Sbh_Threshold) {
                    if (CALL(Sbh_ResizeBlock, region, (uint32_t)ptr, size) != 0) {
                        result = (uint32_t)ptr;
                    } else {
                        result = CALL(Sbh_AllocBlock, size);
                        if (result != 0) {
                            moved = FIELD(uint32_t, ptr, -4) - 1;
                            if (moved >= size) moved = size;
                            CALL(Memory_MoveBlock, result, (uint32_t)ptr, moved);
                            CALL(Sbh_FreeBlock, region, (uint32_t)ptr);
                        }
                    }
                }
                if (result == 0) {
                    if (size == 0) size = 1;
                    size = (size + 0xf) & 0xfffffff0;
                    result = WIN32(HeapAlloc, Heap_Handle, 0, size);
                    if (result != 0) {
                        moved = FIELD(uint32_t, ptr, -4) - 1;
                        if (moved >= size) moved = size;
                        CALL(Memory_MoveBlock, result, (uint32_t)ptr, moved);
                        CALL(Sbh_FreeBlock, region, (uint32_t)ptr);
                    }
                }
                CALL(Crt_Unlock, 9);
            }
            if (result != 0) return (void *)result;
        }
        if (Heap_NewMode == 0) return (void *)result;
        if (CALL(Heap_CallNewHandler, size) == 0) return NULL;
    }
}
