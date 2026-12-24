#include "../decomp.h"

static void release(uint32_t text)
{
    if (!text) return;
    uint8_t *users = (uint8_t *)(uintptr_t)(text - 1);
    if (*users == 0 || *users == 0xff) CALL_CDECL(0x54a2d0, text - 1);
    else --*users;
}

/* opens the key named by the first string, reads the value named by the second, and releases both strings */
GAME_FN(0x482980, THISCALL, uint32_t, Registry_QueryValue_482980,
        (void *self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7, uint32_t data, uint32_t size)) {
    uint32_t type = 3, hkey, copy[4];

    CALL_THIS(0x448b00, copy, STACK_ARGS(uint32_t, 0));
    CALL_THIS(0x482440, self, copy[0], copy[1], copy[2], copy[3], &hkey);

    uint32_t status = CALL_STD(GAME_VAR(uint32_t, 0x5da010), hkey, a5 ? a5 : 0x5da40c, 0,
                               &type, data, &size);

    release(a1);
    release(a5);
    return status;
}
