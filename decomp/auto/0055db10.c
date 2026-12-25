#include "../decomp.h"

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
