#include "../decomp.h"

/* fills a new text layout with its default styles, empty word lists and default colors */
GAME_FN(0x563140, THISCALL, uint8_t *, Text_Init, (uint8_t *layout)) {
    uint8_t empty_alloc;

    CALL(TextStyle_Init, layout + 0xc);
    CALL(TextStyle_Init, layout + 0x7c);

    empty_alloc = ORIG_STACK(uint8_t, 0xf);
    FIELD(uint32_t, layout, 0xf0) = 0;
    FIELD(uint8_t, layout, 0xec) = empty_alloc;
    FIELD(uint32_t, layout, 0xf4) = 0;
    FIELD(uint32_t, layout, 0xf8) = 0;

    CALL(Array_ConstructEach, (uint32_t)(layout + 0xfc), 0x10, 0x10, AT_Vector_ConstructElement, AT_Vector_Free);

    empty_alloc = ORIG_STACK(uint8_t, 0xf);
    FIELD(uint8_t, layout, 0x1fc) = empty_alloc;
    FIELD(uint32_t, layout, 0x200) = 0;
    FIELD(uint32_t, layout, 0x204) = 0;
    FIELD(uint32_t, layout, 0x208) = 0;
    FIELD(uint8_t, layout, 0x354) = empty_alloc;
    FIELD(uint32_t, layout, 0x358) = 0;
    FIELD(uint32_t, layout, 0x35c) = 0;
    FIELD(uint32_t, layout, 0x360) = 0;
    FIELD(uint8_t, layout, 0x364) = empty_alloc;
    FIELD(uint32_t, layout, 0x368) = 0;
    FIELD(uint32_t, layout, 0x36c) = 0;
    FIELD(uint32_t, layout, 0x370) = 0;
    FIELD(uint32_t, layout, 0x390) = 0;
    FIELD(uint32_t, layout, 0x38c) = ADDR(TextObjectRef_Vtable);
    FIELD(uint32_t, layout, 0x398) = 0;
    FIELD(uint32_t, layout, 0x394) = 0;
    FIELD(uint32_t, layout, 0x3a4) = 0;
    FIELD(uint32_t, layout, 0x3a0) = ADDR(StringListRef_Vtable);
    FIELD(uint32_t, layout, 0x3ac) = 0;
    FIELD(uint32_t, layout, 0x3a8) = 0;
    FIELD(uint32_t, layout, 0x3b8) = 0;
    FIELD(uint32_t, layout, 0x3b4) = ADDR(TextPictureRef_Vtable);
    FIELD(uint32_t, layout, 0x3c0) = 0;
    FIELD(uint32_t, layout, 0x3bc) = 0;
    FIELD(uint32_t, layout, 0x000) = ADDR(Text_Vtable);
    FIELD(uint8_t, layout, 0x20c) = 0;
    FIELD(uint8_t, layout, 0x30c) = 1;
    FIELD(uint32_t, layout, 0x374) = 0;
    FIELD(uint32_t, layout, 0x378) = 0;
    FIELD(uint8_t, layout, 0x380) = 0;
    FIELD(uint32_t, layout, 0x384) = 0x808080u;
    FIELD(uint32_t, layout, 0x388) = 0xffffffffu;
    FIELD(uint32_t, layout, 0x39c) = 0;
    for (uint32_t i = 0; i < 0x10; i++) {
        FIELD(uint32_t, layout, 0x314 + i * 4) = 0;
    }
    FIELD(uint8_t, layout, 0x3b0) = 0;
    return layout;
}
