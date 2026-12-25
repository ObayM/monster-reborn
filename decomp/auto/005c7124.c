#include "../decomp.h"

/* a small-block-heap block keeps its size in the header just below it, minus one */
static uint32_t Sbh_BlockSize(void *block) {
    return FIELD(uint32_t, block, -4) - 1;
}

/* copy the old contents into a new block and give the old one back to its region */
static void Sbh_Relocate(void *dst, void *src, uint32_t size, uint32_t region) {
    uint32_t moved = Sbh_BlockSize(src);
    if (moved >= size) moved = size;
    CALL(Memory_MoveBlock, dst, src, moved);
    CALL(Sbh_FreeBlock, region, src);
}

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
            CALL(Crt_Lock, 9);
            uint32_t region = CALL(Sbh_FindRegion, ptr);
            if (region == 0) {
                /* not a small-block-heap block: let Windows move it */
                CALL(Crt_Unlock, 9);
                if (size == 0) size = 1;
                size = (size + 0xf) & 0xfffffff0;
                result = WIN32(HeapReAlloc, Heap_Handle, 0, ptr, size);
            } else {
                if (size <= Sbh_Threshold) {
                    if (CALL(Sbh_ResizeBlock, region, ptr, size) != 0) {
                        result = (uint32_t)ptr;
                    } else {
                        result = CALL(Sbh_AllocBlock, size);
                        if (result != 0) Sbh_Relocate((void *)result, ptr, size, region);
                    }
                }
                if (result == 0) {
                    /* too big for the small-block heap: fall back to the Windows heap */
                    if (size == 0) size = 1;
                    size = (size + 0xf) & 0xfffffff0;
                    result = WIN32(HeapAlloc, Heap_Handle, 0, size);
                    if (result != 0) Sbh_Relocate((void *)result, ptr, size, region);
                }
                CALL(Crt_Unlock, 9);
            }
            if (result != 0) return (void *)result;
        }
        if (Heap_NewMode == 0) return (void *)result;
        if (CALL(Heap_CallNewHandler, size) == 0) return NULL;
    }
}
