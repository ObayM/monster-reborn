#include "../types/std.h"

/* allocates and initializes an inner game object, then fills the small wrapper structure */
GAME_FN(0x47b8d0, STDCALL, uint32_t, JapaneseTextFactory_CreateBox, (uint8_t *out)) {
    uint8_t *box = (uint8_t *)CALL(Mem_Alloc, 0x454);
    uint8_t *layout_ref = (uint8_t *)0;

    if (box) {
        CALL(Text_Init, box);

        layout_ref = box + 0x3c4;
        *(uint32_t *)layout_ref = ADDR(TextLayoutRef_BaseVtable);
        FIELD(uint32_t, box, 0x3c8) = 0;
        FIELD(uint8_t, box, 0x3d0) = 0;
        FIELD(uint32_t, box, 0x0) = ADDR(JapaneseTextBox_Vtable);
        *(uint32_t *)layout_ref = (ADDR(JapaneseTextFactory_Vtable) + 0x4c);

        /* the hanging characters, a std::string passed by value */
        uint32_t chars[4];
        chars[0] = (ORIG_STACK(uint32_t, -0x10) & 0xffffff00u) | (uint32_t)(uint8_t)(uint32_t)out;
        chars[1] = 0;
        chars[2] = 0;
        chars[3] = 0;

        const uint8_t *literal = (const uint8_t *)ADDR(JapaneseTextFactory_Punctuation);
        uint32_t len = 0;
        while (literal[len] != 0) {
            ++len;
        }

        if (CALL(String_Reserve, chars, len, 1) & 0xffu) {
            uint8_t *dst = (uint8_t *)chars[1];
            for (uint32_t i = 0; i < len; ++i) {
                dst[i] = literal[i];
            }
            CALL(String_SetLength, chars, len);
        }

        CALL(JapaneseText_SetHangingChars, box, chars[0], chars[1], chars[2], chars[3]);
        CALL(Surface_Construct, box + 0x3d4);
        FIELD(uint32_t, box, 0x0) = (ADDR(JapaneseTextFactory_Vtable) + 0x34);
        *(uint32_t *)layout_ref = (ADDR(JapaneseTextFactory_Vtable) + 0xc);
    }

    SharedRef *ref = (SharedRef *)out;
    ref->obj = layout_ref;
    ref->vtbl = ADDR(SharedRef_TextLayoutVtable);
    ref->prev = ref;
    ref->next = ref;
    return (uint32_t)out;
}
