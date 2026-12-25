#include "../pictures.h"
#include "../types/text_layout.h"

/* an empty std::vector: the allocator byte from the caller's frame, no elements yet */
static void Vector_Empty(Vector *vector, uint8_t alloc) {
    vector->alloc = alloc;
    vector->first = NULL;
    vector->last = NULL;
    vector->end = NULL;
}

/* fills a new text layout with its default styles, empty word lists and default colors */
GAME_FN(0x563140, THISCALL, TextLayout *, Text_Init, (TextLayout *layout)) {
    CALL(TextStyle_Init, &layout->start);
    CALL(TextStyle_Init, &layout->current);

    uint8_t empty_alloc = ORIG_STACK(uint8_t, 0xf);
    Vector_Empty(&layout->words, empty_alloc);

    CALL(Array_ConstructEach, layout->unknown_fc, 0x10, 0x10, AT_Vector_ConstructElement, AT_Vector_Free);

    empty_alloc = ORIG_STACK(uint8_t, 0xf);
    Vector_Empty(&layout->unknown_1fc, empty_alloc);
    Vector_Empty(&FIELD(Vector, layout, 0x354), empty_alloc);
    Vector_Empty(&FIELD(Vector, layout, 0x364), empty_alloc);

    layout->object.obj = NULL;
    layout->object.vtbl = ADDR(TextObjectRef_Vtable);
    layout->object.prev = NULL;
    layout->object.next = NULL;

    layout->strings.obj = NULL;
    layout->strings.vtbl = ADDR(StringListRef_Vtable);
    layout->strings.prev = NULL;
    layout->strings.next = NULL;

    layout->picture.obj = NULL;
    layout->picture.vtbl = ADDR(TextPictureRef_Vtable);
    layout->picture.prev = NULL;
    layout->picture.next = NULL;

    layout->vtbl = ADDR(Text_Vtable);
    layout->unknown_20c[0] = 0;
    layout->unknown_20c[0x100] = 1;
    layout->pending_char = 0;
    layout->pending_result = 0;
    layout->override_style = 0;
    layout->override_color = 0x808080;
    layout->override_384 = 0xffffffff;
    layout->pushed_text = NULL;
    uint32_t *slots = (uint32_t *)&layout->unknown_20c[0x108];
    for (uint32_t i = 0; i < 0x10; i++) {
        slots[i] = 0;
    }
    layout->vertical = 0;
    return layout;
}
