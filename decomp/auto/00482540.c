#include "../decomp.h"

static void ReleaseStringRef(uint32_t p) {
    if (p != 0) {
        uint8_t b = *(uint8_t *)(p - 1);
        if (b == 0 || b == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(b - 1);
        }
    }
}

/* sets a registry value and releases associated string references */
GAME_FN(0x482540, THISCALL, uint32_t, RegSetValue_482540, (
    uint32_t self,
    uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3,
    uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7,
    uint32_t arg8, uint32_t arg9, uint32_t arg10, uint32_t arg11)) {

    uint8_t *gf = (uint8_t *)guest_frame();
    uint32_t tmp[4] = {0, 0, 0, 0};
    uint32_t slot = (uint32_t)tmp;

    CALL_THIS(0x448b00, (uint32_t)tmp, (uint32_t)(gf + 0x20));
    CALL_THIS(0x482440, self, tmp[0], tmp[1], tmp[2], tmp[3], (uint32_t)&slot);

    uint32_t val9 = *(uint32_t *)(gf + 0x44);
    uint32_t val5 = *(uint32_t *)(gf + 0x34);
    uint32_t val10 = *(uint32_t *)(gf + 0x48);

    uint32_t lpData = (val9 != 0) ? val9 : 0x5da40c;
    uint32_t lpValueName = (val5 != 0) ? val5 : 0x5da40c;

    uint32_t status = CALL_STD(GAME_VAR(uint32_t, 0x5da00c),
                               slot, lpValueName, 0, 1, lpData, val10);

    uint32_t p1 = *(uint32_t *)(gf + 0x24);
    ReleaseStringRef(p1);

    *(uint32_t *)(gf + 0x24) = 0;
    *(uint32_t *)(gf + 0x28) = 0;
    *(uint32_t *)(gf + 0x2c) = 0;

    if (val5 != 0) ReleaseStringRef(val5);
    if (val9 != 0) ReleaseStringRef(val9);

    return status;
}
