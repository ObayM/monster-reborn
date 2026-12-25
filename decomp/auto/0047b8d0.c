#include "../types/surface.h"

/* the Japanese text box: 0x454 bytes, the surface at the end fills it out exactly */
typedef struct JapaneseTextBox {
    uint32_t vtbl;              /* 0x00 */
    uint8_t unknown_04[0x3c0];  /* 0x04 */
    uint32_t layout_vtbl;       /* 0x3c4 */
    uint32_t unknown_3c8;       /* 0x3c8 */
    uint8_t unknown_3cc[4];     /* 0x3cc */
    uint8_t unknown_3d0;        /* 0x3d0 */
    uint8_t unknown_3d1[3];     /* 0x3d1 */
    Surface surface;            /* 0x3d4 */
} JapaneseTextBox;
_Static_assert(sizeof(JapaneseTextBox) == 0x454, "JapaneseTextBox");
_Static_assert(offsetof(JapaneseTextBox, layout_vtbl) == 0x3c4, "JapaneseTextBox.layout_vtbl");
_Static_assert(offsetof(JapaneseTextBox, surface) == 0x3d4, "JapaneseTextBox.surface");

/* allocates and initializes an inner game object, then fills the small wrapper structure */
GAME_FN(0x47b8d0, STDCALL, uint32_t, JapaneseTextFactory_CreateBox, (SharedRef *out)) {
    JapaneseTextBox *box = (JapaneseTextBox *)CALL(Mem_Alloc, 0x454);
    uint32_t *layout_vtbl = NULL;

    if (box) {
        CALL(Text_Init, box);

        layout_vtbl = &box->layout_vtbl;
        *layout_vtbl = ADDR(TextLayoutRef_BaseVtable);
        box->unknown_3c8 = 0;
        box->unknown_3d0 = 0;
        box->vtbl = ADDR(JapaneseTextBox_Vtable);
        *layout_vtbl = ADDR(JapaneseTextFactory_Vtable) + 0x4c;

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

        if (CALL(String_Reserve, (String *)chars, len, 1) & 0xffu) {
            uint8_t *text = (uint8_t *)chars[1];
            for (uint32_t i = 0; i < len; ++i) {
                text[i] = literal[i];
            }
            CALL(String_SetLength, (String *)chars, len);
        }

        CALL(JapaneseText_SetHangingChars, box, chars[0], chars[1], chars[2], chars[3]);
        CALL(Surface_Construct, &box->surface);
        box->vtbl = ADDR(JapaneseTextFactory_Vtable) + 0x34;
        *layout_vtbl = ADDR(JapaneseTextFactory_Vtable) + 0xc;
    }

    out->obj = layout_vtbl;
    out->vtbl = ADDR(SharedRef_TextLayoutVtable);
    out->prev = out;
    out->next = out;
    return (uint32_t)out;
}
