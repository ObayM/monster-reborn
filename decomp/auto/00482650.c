#include "../decomp.h"

static void ReleaseRef_482650(uint32_t p) {
    if (p != 0) {
        uint8_t *hdr = (uint8_t *)(p - 1);
        uint8_t c = *hdr;
        if (c == 0 || c == 0xFF) {
            (void)CALL_CDECL(0x54a2d0, p - 1);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
}

/* writes a binary registry value under a key opened/created from a by-value string object */
GAME_FN(0x482650, THISCALL, uint32_t, RegKey_SetBinary_482650,
        (uint32_t self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9, uint32_t a10))
{
    uint32_t temp[4];
    uint32_t out;
    uint32_t name;
    uint32_t status;

    out = (uint32_t)temp;
    (void)CALL_THIS(0x448b00, temp, &a1);
    (void)CALL_THIS(0x482440, self, temp[0], temp[1], temp[2], temp[3], &out);

    uint32_t name_arg = a6;
    name = (name_arg != 0) ? name_arg : 0x5da40c;

    status = CALL_STD(GAME_VAR(uint32_t, 0x5da00c), out, name, 0, 3, a9, a10);

    ReleaseRef_482650(a2);
    *(volatile uint32_t *)&a2 = 0;
    *(volatile uint32_t *)&a3 = 0;
    *(volatile uint32_t *)&a4 = 0;

    ReleaseRef_482650(name_arg);

    return status;
}
