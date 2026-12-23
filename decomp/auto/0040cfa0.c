#include "../decomp.h"

/* updates a device/input state block and dispatches an event when the flag byte is clear */
GAME_FN(0x40cfa0, CDECLCALL, uint32_t, sub_40cfa0, (void)) {
    uint32_t g = GAME_VAR(uint32_t, 0xa5506c);
    uint32_t local_4 = g & 0xff;           /* byte 0xa5506c */
    uint32_t local_8 = (g >> 8) & 0xff;    /* byte 0xa5506d */
    uint32_t b6e = (g >> 16) & 0xff;       /* byte 0xa5506e */
    uint32_t b6f = (g >> 24) & 0xff;       /* byte 0xa5506f */
    void *obj = (void *)GAME_VAR(uint32_t, 0x5f300c);
    uint32_t w0 = GAME_VAR(uint32_t, 0xa5506a);

    if (((w0 >> 8) & 0xff) == 0) {         /* byte 0xa5506b */
        uint32_t byte6a = w0 & 0xff;
        GAME_VAR(uint16_t, 0xa5506a) = (uint16_t)((byte6a & 0xff) ^ 0x100);
        CALL_CDECL(0x44ef40, 6);

        uint32_t ebx = b6e & 1;
        ebx |= b6f * 2;
        ebx <<= 13;
        ebx |= local_8 & 0x1f;
        ebx <<= 1;
        ebx |= local_4 & 1;
        local_8 = (uint32_t)(uint16_t)ebx;

        return CALL_THIS(0x41d580, obj, &local_8);
    }

    uint32_t ret = CALL_THIS(0x41d0c0, obj);
    if ((ret & 0xff) == 0) {
        GAME_VAR(uint16_t, 0xa5506a) &= 0xfffeu;
    }
    return ret;
}
