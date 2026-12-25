#include "../pictures.h"
#include "../types/text_layout.h"

/* destructor: lets go of the shared picture, string list and text object, frees the word array and clears the styles */
GAME_FN(0x4597d0, THISCALL, void, TextLayout_Destruct, (TextLayout *layout)) {
    layout->vtbl = ADDR(TextLayout_Vtable);

    layout->picture.vtbl = ADDR(TextPictureRef_Vtable);
    CALL(SharedRef_ResetImage, &layout->picture);
    layout->picture.vtbl = ADDR(BaseRef_Vtable);

    layout->strings.vtbl = ADDR(StringListRef_Vtable);
    CALL(SharedRef_ReleaseStringList, &layout->strings);
    layout->strings.vtbl = ADDR(BaseRef_Vtable);

    layout->object.vtbl = ADDR(TextObjectRef_Vtable);
    CALL(SharedRef_Release, &layout->object);
    layout->object.vtbl = ADDR(BaseRef_Vtable);
    CALL(String_Tidy, &FIELD(String, layout, 0x364), 1);

    CALL(Mem_Free, FIELD(uint32_t, layout, 0x358));
    FIELD(uint32_t, layout, 0x358) = 0;
    FIELD(uint32_t, layout, 0x35c) = 0;
    FIELD(uint32_t, layout, 0x360) = 0;

    CALL(Mem_Free, FIELD(uint32_t, layout, 0x200));
    FIELD(uint32_t, layout, 0x200) = 0;
    FIELD(uint32_t, layout, 0x204) = 0;
    FIELD(uint32_t, layout, 0x208) = 0;

    CALL(Array_DestructEach, layout->unknown_fc, 0x10, 0x10, AT_Vector_Free);

    CALL_THIS(AT_Vector_FreeOwnedRange, &layout->words, layout->words.first, layout->words.last);
    CALL(Mem_Free, layout->words.first);
    layout->words.first = NULL;
    layout->words.last = NULL;
    layout->words.end = NULL;

    CALL(TextStyle_Destroy, &layout->current);
    CALL(TextStyle_Destroy, &layout->start);

    layout->vtbl = ADDR(TextLayoutRef_BaseVtable);
}
