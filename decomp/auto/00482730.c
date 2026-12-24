#include "../decomp.h"

typedef struct StrObj16 {
    uint32_t w0; /* 0x00 */
    uint32_t w1; /* 0x04 */
    uint32_t w2; /* 0x08 */
    uint32_t w3; /* 0x0c */
} StrObj16;
_Static_assert(sizeof(StrObj16) == 0x10, "StrObj16");

static void ReleaseRefHandle_482730(uint32_t p) {
    if (p != 0) {
        uint8_t *hdr = (uint8_t *)(p - 1);
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, (uint32_t)(p - 1));
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
}

/* copies the by-value string object from the stack arguments, resolves a registry key, writes arg9 as a DWORD, then releases two refcounted handles */
GAME_FN(0x482730, THISCALL, int32_t, Reg_SetValue_482730,
        (uint32_t self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4,
         uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8, uint32_t arg9))
{
    uint32_t *str = STACK_ARGS(uint32_t, 0);
    uint32_t buf[4];
    uint32_t hkey = (uint32_t)(uintptr_t)buf;

    CALL_THIS(0x448b00, buf, str);

    CALL_THIS(0x482440, self, buf[0], buf[1], buf[2], buf[3], &hkey);

    uint32_t name = arg6;

    int32_t status = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da00c),
                                       hkey, name ? name : 0x5da40c, 0, 4, arg9, 4);

    ReleaseRefHandle_482730(arg2);

    str[1] = str[2] = str[3] = 0;

    ReleaseRefHandle_482730(name);

    return status;
}
