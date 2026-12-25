/* Free and calloc */
#include "../decomp.h"

/* CRT free(): releases a block through the small-block heap if it owns it, else HeapFree */
GAME_FN(0x5c50aa, CDECLCALL, void, Crt_Free, (void *p)) {
    if (p != NULL) {
        uint32_t region;
        CALL(Crt_Lock, 9);
        region = CALL(Sbh_FindRegion, (uint32_t)p);
        if (region != 0) {
            CALL(Sbh_FreeBlock, region, (uint32_t)p);
            CALL(Crt_Unlock, 9);
            return;
        }
        CALL(Crt_Unlock, 9);
        WIN32(HeapFree, Heap_Handle, 0, (uint32_t)p);
    }
}

/* calloc: allocate count*size zeroed bytes, via the small-block heap or HeapAlloc */
GAME_FN(0x5c50f2, CDECLCALL, void *, Crt_Calloc, (int count, int size)) {
    uint32_t total = (uint32_t)(count * size);
    uint32_t rounded = total;

    if (rounded < 0xffffffe1u) {
        if (rounded == 0) rounded = 1;
        rounded = (rounded + 0xf) & 0xfffffff0u;
    }
    for (;;) {
        uint32_t p = 0;
        if (rounded < 0xffffffe1u) {
            if (total <= Sbh_Threshold) {
                CALL(Crt_Lock, 9);
                p = CALL(Sbh_AllocBlock, total);
                CALL(Crt_Unlock, 9);
                if (p != 0) {
                    CALL(Crt_MemSet, p, 0, total);
                    return (void *)p;
                }
            }
            p = WIN32(HeapAlloc, Heap_Handle, 8, rounded);
            if (p != 0) return (void *)p;
        }
        if (Heap_NewMode == 0 || CALL(Heap_CallNewHandler, rounded) == 0) return (void *)p;
    }
}

/* the C library's malloc */
GAME_FN(0x5c5b32, CDECLCALL, uint32_t, Crt_Malloc, (uint32_t size)) {
    return CALL(Crt_MallocRetry, size, Heap_NewMode);
}

/* malloc, with the program's out-of-memory function called until it gives up */
GAME_FN(0x5c5b44, CDECLCALL, uint32_t, Crt_MallocRetry, (uint32_t size, int ask_again)) {
    if (size > 0xffffffe0) return 0;
    for (;;) {
        uint32_t block = CALL(Heap_Allocate, size);
        if (block || !ask_again) return block;
        if (!CALL(Heap_CallNewHandler, size)) return 0;
    }
}

/* CRT malloc: small-block heap allocation with fallback to HeapAlloc */
GAME_FN(0x5c5b70, CDECLCALL, uint32_t, Heap_Allocate, (uint32_t size)) {
    if (size <= Sbh_Threshold) {
        CALL(Crt_Lock, 9);
        uint32_t block = CALL(Sbh_AllocBlock, size, 9);
        CALL(Crt_Unlock, 9, size, 9);
        if (block != 0) return block;
    }
    if (size == 0) size = 1;
    size = (size + 0xf) & 0xfffffff0;
    return WIN32(HeapAlloc, Heap_Handle, 0, size);
}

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

/* CRT _msize: returns usable size of a heap block (small-block heap or HeapSize) */
GAME_FN(0x5c725c, CDECLCALL, uint32_t, Crt_Msize, (void *ptr)) {
    CALL(Crt_Lock, 9);
    if (CALL(Sbh_FindRegion, ptr) != 0) {
        uint32_t size = FIELD(uint32_t, ptr, -4) - 9;
        CALL(Crt_Unlock, 9);
        return size;
    }
    CALL(Crt_Unlock, 9);
    return WIN32(HeapSize, Heap_Handle, 0, ptr);
}

/* calls an optional registered callback with param; returns whether it returned nonzero */
GAME_FN(0x5cadc4, CDECLCALL, uint32_t, Heap_CallNewHandler, (uint32_t param)) {
    uint32_t fn = Heap_NewHandler;
    if (fn != 0) {
        if (CALL_CDECL(fn, param) != 0) {
            return 1;
        }
    }
    return 0;
}
