#include "../decomp.h"

/* the fields of the per-thread block that hold their own allocation; the game only frees them,
 * so what each one means stays unknown */
struct CrtThreadData {
    uint8_t unused[0x24];
    uint32_t block0x24;
    uint32_t block0x28;
    uint32_t unused2[1];    /* 0x2c */
    uint32_t block0x30;
    uint32_t unused3[1];    /* 0x34 */
    uint32_t block0x38;
    uint32_t unused4[1];    /* 0x3c */
    uint32_t block0x40;
    uint32_t block0x44;
    uint32_t unused5[2];    /* 0x48 */
    uint32_t block0x50;
};

/* frees the per-thread CRT data block of the given or current thread, then clears the TLS slot */
GAME_FN(0x5c6e1a, CDECLCALL, void, Crt_FreePtd, (void *ptd)) {
    if (Thread_TlsSlot == 0xffffffff) return;
    if (ptd == NULL) ptd = (void *)WIN32(TlsGetValue, Thread_TlsSlot);
    if (ptd != NULL) {
        struct CrtThreadData *data = ptd;
        if (data->block0x24 != 0) CALL(Crt_Free, data->block0x24);
        if (data->block0x28 != 0) CALL(Crt_Free, data->block0x28);
        if (data->block0x30 != 0) CALL(Crt_Free, data->block0x30);
        if (data->block0x38 != 0) CALL(Crt_Free, data->block0x38);
        if (data->block0x40 != 0) CALL(Crt_Free, data->block0x40);
        if (data->block0x44 != 0) CALL(Crt_Free, data->block0x44);
        /* the atexit table is a static, never freed */
        if (data->block0x50 != 0x5f1ec8) CALL(Crt_Free, data->block0x50);
        CALL(Crt_Free, ptd);
    }
    WIN32(TlsSetValue, Thread_TlsSlot, 0);
}
