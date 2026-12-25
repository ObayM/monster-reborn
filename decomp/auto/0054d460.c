#include "../decomp.h"

/* Creates a named mutex (default name if none given), stores handle at this+4, releases the refcounted name string; returns 1 if the mutex already existed (ERROR_ALREADY_EXISTS), else 0 */
GAME_FN(0x54d460, THISCALL, uint32_t, Mutex_Create, (uint32_t self, uint32_t a2, char *name, uint32_t a4, uint32_t a5)) {
    uint32_t h;
    uint32_t err;
    char *lpName;
    char c;

    CALL(Mutex_Release, self);
    lpName = name ? name : (char *)ADDR(String_Empty);
    h = WIN32(CreateMutexA, 0, 1, lpName);
    FIELD(uint32_t, self, 4) = h;
    err = WIN32(GetLastError);
    if (err == 0xb7) {
        if (name) {
            c = name[-1];
            if (c != 0 && (unsigned char)c != 0xff) {
                name[-1] = (char)(c - 1);
                return 1;
            }
            CALL(Mem_Free, name - 1);
        }
        return 1;
    }
    if (name) {
        c = name[-1];
        if (c != 0 && (unsigned char)c != 0xff) {
            name[-1] = (char)(c - 1);
        } else {
            CALL(Mem_Free, name - 1);
        }
    }
    return 0;
}
