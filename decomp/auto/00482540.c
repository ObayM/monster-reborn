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

    uint32_t dst_obj[4];
    uint32_t slot;

    slot = (uint32_t)dst_obj;
    CALL_THIS(0x448b00, (uint32_t)dst_obj, (uint32_t)&arg0);
    CALL_THIS(0x482440, self, dst_obj[0], dst_obj[1], dst_obj[2], dst_obj[3], (uint32_t)&slot);

    uint32_t val5 = arg5;
    uint32_t val9 = arg9;
    uint32_t lpValueName = (val5 != 0) ? val5 : 0x5da40c;
    uint32_t lpData = (val9 != 0) ? val9 : 0x5da40c;
    uint32_t cbData = arg10;

    uint32_t status = CALL_STD(GAME_VAR(uint32_t, 0x5da00c),
                               slot, lpValueName, 0, 1, lpData, cbData);

    ReleaseStringRef(arg1);
    arg1 = 0;
    arg2 = 0;
    arg3 = 0;
    ReleaseStringRef(val5);
    ReleaseStringRef(val9);

    return status;
}
