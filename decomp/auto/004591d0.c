#include "../pictures.h"
#include "../types/text_layout.h"

/* constructs the text layout: its two styles, the word vectors and the shared references it holds */
GAME_FN(0x4591d0, THISCALL, uint32_t, TextLayout_Construct, (TextLayout *self)) {
    Vector *words = &self->words;
    Vector *extra_a = &FIELD(Vector, self, 0x354);
    Vector *extra_b = &FIELD(Vector, self, 0x364);
    uint8_t alloc_byte;
    uint32_t i;

    self->vtbl = ADDR(TextLayoutRef_BaseVtable);

    CALL(TextStyle_Init, &self->start);
    self->start.vtbl = ADDR(TextStyle_Vtable);
    self->start.word_gap = 0;

    CALL(TextStyle_Init, &self->current);
    self->current.vtbl = ADDR(TextStyle_Vtable);
    self->current.word_gap = 0;

    alloc_byte = ORIG_STACK(uint8_t, 0x0f);
    words->alloc = alloc_byte;
    words->first = 0;
    words->last = 0;
    words->end = 0;

    CALL(Array_ConstructEach, self->unknown_fc, 0x10, 0x10, AT_Vector_ConstructElement, AT_Vector_Free);

    alloc_byte = ORIG_STACK(uint8_t, 0x0f);
    self->unknown_1fc.alloc = alloc_byte;
    self->unknown_1fc.first = 0;
    self->unknown_1fc.last = 0;
    self->unknown_1fc.end = 0;

    extra_a->alloc = alloc_byte;
    extra_a->first = 0;
    extra_a->last = 0;
    extra_a->end = 0;

    extra_b->alloc = alloc_byte;
    extra_b->first = 0;
    extra_b->last = 0;
    extra_b->end = 0;

    self->object.obj = 0;
    self->object.vtbl = ADDR(TextObjectRef_Vtable);
    self->object.prev = 0;
    self->object.next = 0;

    self->strings.obj = 0;
    self->strings.vtbl = ADDR(StringListRef_Vtable);
    self->strings.prev = 0;
    self->strings.next = 0;

    self->picture.obj = 0;
    self->picture.vtbl = ADDR(TextPictureRef_Vtable);
    self->picture.prev = 0;
    self->picture.next = 0;

    self->vtbl = ADDR(TextLayout_Vtable);
    self->unknown_20c[0] = 0;
    self->unknown_20c[0x100] = 1;
    self->pending_char = 0;
    self->pending_result = 0;
    self->override_style = 0;
    self->override_color = 0x00808080;
    self->override_384 = 0xffffffff;
    self->pushed_text = 0;

    for (i = 0; i < 0x10; ++i) {
        FIELD(uint32_t, self, 0x314 + i * 4) = 0;
    }

    self->vertical = 0;
    self->parsing = 0;

    return (uint32_t)self;
}
