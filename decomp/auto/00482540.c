#include "../decomp.h"

static void ReleaseStringRef(uint32_t p) {
    if (p != 0) {
        uint8_t b = *(uint8_t *)(p - 1);
        if (b == 0 || b == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(b - 1);
        }
    }
}

/* sets a registry value and releases associated string references */
GAME_FN(0x482540, THISCALL, uint32_t, Registry_SetString, (
    uint32_t self,
    uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3,
    uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7,
    uint32_t arg8, uint32_t arg9, uint32_t arg10, uint32_t arg11)) {

    uint32_t *str = STACK_ARGS(uint32_t, 0);
    uint32_t tmp[4];
    uint32_t slot = (uint32_t)(uintptr_t)tmp;

    CALL(String_CopyConstruct, tmp, str);
    CALL(Registry_OpenKey, self, tmp[0], tmp[1], tmp[2], tmp[3], &slot);

    uint32_t name = arg5;
    uint32_t data = arg9;

    uint32_t status = WIN32(RegSetValueExA,
                               slot, name ? name : ADDR(String_Empty), 0, 1,
                               data ? data : ADDR(String_Empty), arg10);

    ReleaseStringRef(arg1);

    str[1] = str[2] = str[3] = 0;

    ReleaseStringRef(name);
    ReleaseStringRef(data);

    return status;
}
