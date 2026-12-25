#include "../decomp.h"

/* Creates a named mutex (default name if none given), stores the handle at this+4, releases the
 * refcounted name string; returns 1 if the mutex already existed (ERROR_ALREADY_EXISTS), else 0 */
GAME_FN(0x54d460, THISCALL, uint32_t, Mutex_Create, (uint32_t self, uint32_t arg2, char *name, uint32_t arg4, uint32_t arg5)) {
    char *mutex_name;
    uint32_t handle;
    uint32_t error;
    char users;

    CALL(Mutex_Release, self);
    mutex_name = name ? name : (char *)ADDR(String_Empty);
    handle = WIN32(CreateMutexA, 0, 1, mutex_name);
    FIELD(uint32_t, self, 4) = handle;
    error = WIN32(GetLastError);
    if (error == 0xb7) {
        if (name) {
            users = name[-1];
            if (users != 0 && (unsigned char)users != 0xff) {
                name[-1] = (char)(users - 1);
                return 1;
            }
            CALL(Mem_Free, name - 1);
        }
        return 1;
    }
    if (name) {
        users = name[-1];
        if (users != 0 && (unsigned char)users != 0xff) {
            name[-1] = (char)(users - 1);
        } else {
            CALL(Mem_Free, name - 1);
        }
    }
    return 0;
}
