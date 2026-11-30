#include "../decomp.h"

/* CRT realloc */
GAME_FN(0x5c7124, CDECLCALL, void *, crt_realloc_5c7124, (void *ptr, uint32_t size)) {
    uint32_t edi;
    uint32_t hdr;
    uint32_t n;

    if (ptr == NULL) {
        return (void *)CALL_CDECL(0x5c5b32, size);
    }
    if (size == 0) {
        CALL_CDECL(0x5c50aa, ptr);
        return NULL;
    }
    for (;;) {
        edi = 0;
        if (size <= 0xffffffe0) {
            CALL_CDECL(0x5c646e, 9);
            hdr = CALL_CDECL(0x5ca2c3, ptr);
            if (hdr == 0) {
                CALL_CDECL(0x5c64cf, 9);
                if (size == 0) size = 1;
                size = (size + 0xf) & 0xfffffff0;
                edi = CALL_STD(GAME_VAR(uint32_t, 0x5da120), GAME_VAR(uint32_t, 0xa596fc), 0, (uint32_t)ptr, size);
            } else {
                if (size <= GAME_VAR(uint32_t, 0x5f1c14)) {
                    if (CALL_CDECL(0x5caace, hdr, (uint32_t)ptr, size) != 0) {
                        edi = (uint32_t)ptr;
                    } else {
                        edi = CALL_CDECL(0x5ca619, size);
                        if (edi != 0) {
                            n = FIELD(uint32_t, ptr, -4) - 1;
                            if (n >= size) n = size;
                            CALL_CDECL(0x5c6110, edi, (uint32_t)ptr, n);
                            CALL_CDECL(0x5ca2ee, hdr, (uint32_t)ptr);
                        }
                    }
                }
                if (edi == 0) {
                    if (size == 0) size = 1;
                    size = (size + 0xf) & 0xfffffff0;
                    edi = CALL_STD(GAME_VAR(uint32_t, 0x5da164), GAME_VAR(uint32_t, 0xa596fc), 0, size);
                    if (edi != 0) {
                        n = FIELD(uint32_t, ptr, -4) - 1;
                        if (n >= size) n = size;
                        CALL_CDECL(0x5c6110, edi, (uint32_t)ptr, n);
                        CALL_CDECL(0x5ca2ee, hdr, (uint32_t)ptr);
                    }
                }
                CALL_CDECL(0x5c64cf, 9);
            }
            if (edi != 0) return (void *)edi;
        }
        if (GAME_VAR(uint32_t, 0xa53b4c) == 0) return (void *)edi;
        if (CALL_CDECL(0x5cadc4, size) == 0) return NULL;
    }
}
