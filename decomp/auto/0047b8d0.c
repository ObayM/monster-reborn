#include "../decomp.h"

/* allocates and initializes an inner game object, then fills the small wrapper structure */
GAME_FN(0x47b8d0, STDCALL, uint32_t, JapaneseTextFactory_CreateBox, (uint8_t *out)) {
    uint8_t *obj = (uint8_t *)CALL(Mem_Alloc, 0x454);
    uint8_t *inner = (uint8_t *)0;
    uint32_t s[4];

    if (obj != (uint8_t *)0) {
        CALL(Text_Init, obj);

        inner = obj + 0x3c4;
        FIELD(uint32_t, obj, 0x3c4) = ADDR(TextLayoutRef_BaseVtable);
        FIELD(uint32_t, obj, 0x3c8) = 0;
        FIELD(uint8_t, obj, 0x3d0) = 0;
        FIELD(uint32_t, obj, 0x0) = ADDR(JapaneseTextBox_Vtable);
        FIELD(uint32_t, obj, 0x3c4) = 0x5dba64;

        s[0] = (ORIG_STACK(uint32_t, -0x10) & 0xffffff00u) | (uint32_t)(uint8_t)(uint32_t)out;
        s[1] = 0;
        s[2] = 0;
        s[3] = 0;

        uint32_t len = 0;
        const uint8_t *lit = (const uint8_t *)0x5ec6d8;
        while (lit[len] != 0) {
            ++len;
        }

        uint32_t ok = CALL(String_Reserve, s, len, 1);
        if ((ok & 0xffu) != 0) {
            uint8_t *dst = (uint8_t *)s[1];
            for (uint32_t i = 0; i < len; ++i) {
                dst[i] = lit[i];
            }
            CALL(String_SetLength, s, len);
        }

        CALL(JapaneseText_SetHangingChars, obj, s[0], s[1], s[2], s[3]);
        CALL(Surface_Construct, obj + 0x3d4);
        FIELD(uint32_t, obj, 0x0) = 0x5dba4c;
        FIELD(uint32_t, inner, 0x0) = 0x5dba24;
    }

    FIELD(uint32_t, out, 0x4) = (uint32_t)inner;
    FIELD(uint32_t, out, 0x0) = ADDR(SharedRef_TextLayoutVtable);
    FIELD(uint32_t, out, 0xc) = (uint32_t)out;
    FIELD(uint32_t, out, 0x8) = (uint32_t)out;
    return (uint32_t)out;
}
