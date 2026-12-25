#include "../decomp.h"

/* constructs an object, builds a string from the module path, and sets a flag at +8 depending on the result of a check on it */
GAME_FN(0x55db10, THISCALL, void *, SingleInstance_Construct, (void *self)) {
    char buf[260];
    char buf2[260];
    uint32_t s1[4];
    uint32_t s2[7];
    uint8_t pad = 0;
    uint32_t i, len;

    CALL(Mutex_Construct, self);
    WIN32(GetModuleFileNameA, WinApp_Instance, buf, 0x104);
    WIN32(lstrcpyA, buf2, buf);

    i = 0;
    do {
        if (buf[i] == '\\') {
            buf[i] = '+';
        } else if (buf[i] == 0) {
            break;
        }
        i++;
    } while ((int32_t)i < 0x104);

    ((uint8_t *)&s1[0])[0] = pad;
    s1[1] = 0;
    s1[2] = 0;
    s1[3] = 0;
    len = 0;
    while (buf[len] != 0) len++;

    if ((uint8_t)CALL(String_Reserve, s1, len, 1) != 0) {
        uint8_t *dst = (uint8_t *)s1[1];
        uint32_t k;
        for (k = 0; k < len; k++) dst[k] = (uint8_t)buf[k];
        s1[2] = len;
        ((uint8_t *)s1[1])[len] = 0;
    }

    if (CALL(Mutex_Create, self, s1[0], s1[1], s1[2], s1[3]) != 0) {
        uint8_t *p;
        ((uint8_t *)&s2[0])[0] = pad;
        s2[1] = 0;
        s2[2] = 0;
        s2[3] = 0;
        CALL(WindowFinder_ActivateByExePath, s2, buf2);
        FIELD(uint8_t, self, 8) = 0;
        p = (uint8_t *)s2[1];
        if (p != 0) {
            uint8_t rc = p[-1];
            if (rc == 0 || rc == 0xff) {
                CALL(Mem_Free, p - 1);
            } else {
                p[-1] = (uint8_t)(rc - 1);
            }
        }
    } else {
        FIELD(uint8_t, self, 8) = 1;
    }
    return self;
}
