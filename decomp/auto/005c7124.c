#include "../decomp.h"

/* CRT realloc */
GAME_FN(0x5c7124, CDECLCALL, void *, Crt_Realloc, (void *ptr, uint32_t size)) {
    uint32_t edi;
    uint32_t hdr;
    uint32_t n;

    if (ptr == NULL) {
        return (void *)CALL(Crt_Malloc, size);
    }
    if (size == 0) {
        CALL(Crt_Free, ptr);
        return NULL;
    }
    for (;;) {
        edi = 0;
        if (size <= 0xffffffe0) {
            CALL(Crt_Lock, 9);
            hdr = CALL(Sbh_FindRegion, ptr);
            if (hdr == 0) {
                CALL(Crt_Unlock, 9);
                if (size == 0) size = 1;
                size = (size + 0xf) & 0xfffffff0;
                edi = WIN32(HeapReAlloc, Heap_Handle, 0, (uint32_t)ptr, size);
            } else {
                if (size <= Sbh_Threshold) {
                    if (CALL(Sbh_ResizeBlock, hdr, (uint32_t)ptr, size) != 0) {
                        edi = (uint32_t)ptr;
                    } else {
                        edi = CALL(Sbh_AllocBlock, size);
                        if (edi != 0) {
                            n = FIELD(uint32_t, ptr, -4) - 1;
                            if (n >= size) n = size;
                            CALL(Memory_MoveBlock, edi, (uint32_t)ptr, n);
                            CALL(Sbh_FreeBlock, hdr, (uint32_t)ptr);
                        }
                    }
                }
                if (edi == 0) {
                    if (size == 0) size = 1;
                    size = (size + 0xf) & 0xfffffff0;
                    edi = WIN32(HeapAlloc, Heap_Handle, 0, size);
                    if (edi != 0) {
                        n = FIELD(uint32_t, ptr, -4) - 1;
                        if (n >= size) n = size;
                        CALL(Memory_MoveBlock, edi, (uint32_t)ptr, n);
                        CALL(Sbh_FreeBlock, hdr, (uint32_t)ptr);
                    }
                }
                CALL(Crt_Unlock, 9);
            }
            if (edi != 0) return (void *)edi;
        }
        if (Heap_NewMode == 0) return (void *)edi;
        if (CALL(Heap_CallNewHandler, size) == 0) return NULL;
    }
}
