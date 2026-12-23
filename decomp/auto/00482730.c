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
    uint8_t *gf = (uint8_t *)guest_frame();
    uint32_t *hkey_slot = (uint32_t *)(gf + 0x08);
    StrObj16 buf = {0, 0, 0, 0};
    uint32_t source;
    uint32_t value_name;
    uint32_t esi_val;
    uint32_t arg9_val;
    uint32_t arg2_val;
    int32_t status;

    *hkey_slot = (uint32_t)(uintptr_t)&buf;

    source = (uint32_t)(uintptr_t)(gf + 0x1c);
    CALL_THIS(0x448b00, &buf, source);

    CALL_THIS(0x482440, self, buf.w0, buf.w1, buf.w2, buf.w3,
              (uint32_t)(uintptr_t)hkey_slot);

    esi_val = *(uint32_t *)(gf + 0x30);
    value_name = (esi_val != 0) ? esi_val : (uint32_t)(uintptr_t)(const char *)0x5da40c;
    arg9_val = *(uint32_t *)(gf + 0x3c);

    status = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da00c),
                               *hkey_slot, value_name, 0, 4, arg9_val, 4);

    arg2_val = *(uint32_t *)(gf + 0x20);
    ReleaseRefHandle_482730(arg2_val);

    *(uint32_t *)(gf + 0x20) = 0;
    *(uint32_t *)(gf + 0x24) = 0;
    *(uint32_t *)(gf + 0x28) = 0;

    if (esi_val != 0) {
        ReleaseRefHandle_482730(esi_val);
    }

    return status;
}
