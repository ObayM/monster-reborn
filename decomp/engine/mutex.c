/* Named mutex */
#include "../decomp.h"

/* constructor: installs the vtable and zeroes the handle field */
GAME_FN(0x54d420, THISCALL, void *, Mutex_Construct, (void *self))
{
    *(uint32_t *)self = ADDR(Mutex_Vtable);
    FIELD(uint32_t, self, 4) = 0;
    return self;
}

GAME_DELETE(0x54d430, Mutex_Delete, Mutex_Destruct)

/* destructor: back to the base vtable, then release the handle */
GAME_FN(0x54d450, THISCALL, uint32_t, Mutex_Destruct, (uint32_t *self)) {
    *self = ADDR(Mutex_Vtable);
    return CALL(Mutex_Release, self);
}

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

/* waits (infinitely) on the event/handle stored at this+4 */
GAME_FN(0x54d540, THISCALL, uint32_t, Mutex_Wait, (void *self)) {
    return WIN32(WaitForSingleObject, FIELD(uint32_t, self, 0x04), 0xffffffff);
}

/* releases and closes the mutex handle stored at +4, then clears it */
GAME_FN(0x54d550, THISCALL, void, Mutex_Release, (void *self)) {
    if (FIELD(uint32_t, self, 4) != 0) {
        WIN32(ReleaseMutex, FIELD(uint32_t, self, 4));
        WIN32(CloseHandle, FIELD(uint32_t, self, 4));
        FIELD(uint32_t, self, 4) = 0;
    }
}

/* takes a std::string by value (four 32-bit halves), builds a substring temp from it, passes that to
 * Mutex_Create, waits if that returns 1, then releases the argument's refcounted buffer */
GAME_FN(0x54d580, THISCALL, void, Mutex_CreateAndWait, (uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)) {
    uint32_t source[4];
    uint32_t temp[4];
    uint32_t result;
    uint32_t text;
    uint8_t users;

    source[0] = a0; source[1] = a1; source[2] = a2; source[3] = a3;
    temp[0] = (uint8_t)a0;
    temp[1] = 0; temp[2] = 0; temp[3] = 0;

    CALL(String_AssignSub, (uint32_t)temp, (uint32_t)source, 0, String_NoPosition);
    result = CALL(Mutex_Create, self, temp[0], temp[1], temp[2], temp[3]);
    if (result == 1) {
        CALL(Mutex_Wait, self);
    }

    text = source[1];
    if (text != 0) {
        users = FIELD(uint8_t, text, (uint32_t)-1);
        if (users != 0 && users != 0xff) {
            FIELD(uint8_t, text, (uint32_t)-1) = (uint8_t)(users - 1);
            return;
        }
        CALL(Mem_Free, text - 1);
    }
}

GAME_EMPTY_INIT(0x54d670, Mutex_StaticInit1)

/* builds a mutex name from the module path and flags whether another copy is already running */
GAME_FN(0x55db10, THISCALL, void *, SingleInstance_Construct, (void *self)) {
    char module_path[260];
    char exe_path[260];
    uint32_t name[4];
    uint32_t result[7];
    uint8_t pad = 0;
    uint32_t i, len;

    CALL(Mutex_Construct, self);
    WIN32(GetModuleFileNameA, WinApp_Instance, module_path, 0x104);
    WIN32(lstrcpyA, exe_path, module_path);

    i = 0;
    do {
        if (module_path[i] == '\\') {
            module_path[i] = '+';
        } else if (module_path[i] == 0) {
            break;
        }
        i++;
    } while ((int32_t)i < 0x104);

    ((uint8_t *)&name[0])[0] = pad;
    name[1] = 0;
    name[2] = 0;
    name[3] = 0;
    len = 0;
    while (module_path[len] != 0) len++;

    if ((uint8_t)CALL(String_Reserve, name, len, 1) != 0) {
        uint8_t *dst = (uint8_t *)name[1];
        uint32_t k;
        for (k = 0; k < len; k++) dst[k] = (uint8_t)module_path[k];
        name[2] = len;
        ((uint8_t *)name[1])[len] = 0;
    }

    if (CALL(Mutex_Create, self, name[0], name[1], name[2], name[3]) != 0) {
        uint8_t *text;
        ((uint8_t *)&result[0])[0] = pad;
        result[1] = 0;
        result[2] = 0;
        result[3] = 0;
        CALL(WindowFinder_ActivateByExePath, result, exe_path);
        FIELD(uint8_t, self, 8) = 0;
        text = (uint8_t *)result[1];
        if (text != 0) {
            uint8_t users = text[-1];
            if (users == 0 || users == 0xff) {
                CALL(Mem_Free, text - 1);
            } else {
                text[-1] = (uint8_t)(users - 1);
            }
        }
    } else {
        FIELD(uint8_t, self, 8) = 1;
    }
    return self;
}

/* reads the running flag byte */
GAME_FN(0x55dcb0, THISCALL, uint8_t, SingleInstance_IsRunning, (void *self)) {
    return FIELD(uint8_t, self, 8);
}

GAME_EMPTY_INIT(0x55dcc0, Mutex_StaticInit2)
GAME_EMPTY_INIT(0x55dd50, Mutex_StaticInit3)
