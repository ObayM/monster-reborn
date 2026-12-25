#include "../pictures.h"
#include "../types/text_layout.h"

/* tears a text layout down: unlinks its shared refs and frees every buffer it holds */
GAME_FN(0x5632f0, THISCALL, uint32_t, Text_Destroy, (TextLayout *self)) {
    SharedRef *ref = &self->picture;

    self->vtbl = ADDR(Text_Vtable);

    ref->vtbl = ADDR(TextPictureRef_Vtable);
    SHARED_REF_LEAVE(ref, VCALL(obj, 4, 1))
    ref->vtbl = ADDR(BaseRef_Vtable);

    ref = &self->strings;
    ref->vtbl = ADDR(StringListRef_Vtable);
    SHARED_REF_LEAVE(ref, CALL(StringList_Delete, obj, 1))
    ref->vtbl = ADDR(BaseRef_Vtable);

    ref = &self->object;
    ref->vtbl = ADDR(TextObjectRef_Vtable);
    CALL(SharedRef_Release, ref);
    ref->vtbl = ADDR(BaseRef_Vtable);

    CALL(String_Tidy, &FIELD(String, self, 0x364), 1);

    /* two buffers the header doesn't name: the pointer with its count and room */
    CALL(Mem_Free, FIELD(uint32_t, self, 0x358));
    FIELD(uint32_t, self, 0x358) = 0;
    FIELD(uint32_t, self, 0x35c) = 0;
    FIELD(uint32_t, self, 0x360) = 0;

    CALL(Mem_Free, self->unknown_1fc.first);
    self->unknown_1fc.first = NULL;
    self->unknown_1fc.last = NULL;
    self->unknown_1fc.end = NULL;

    CALL(Array_DestructEach, (uint32_t)(uintptr_t)self->unknown_fc, 0x10, 0x10, AT_Vector_Free);

    for (uint8_t *slot = self->words.first, *end = self->words.last; slot != end; slot += 8)
        CALL(ThreadTable_FreeSlot, slot);
    CALL(Mem_Free, self->words.first);
    self->words.first = NULL;
    self->words.last = NULL;
    self->words.end = NULL;

    CALL(TextStyle_Destroy, &self->current);
    return CALL(TextStyle_Destroy, &self->start);
}
