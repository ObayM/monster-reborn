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

    Vector *extra = &FIELD(Vector, layout, 0x354);
    CALL(Mem_Free, extra->first);
    extra->first = NULL;
    extra->last = NULL;
    extra->end = NULL;

    CALL(Mem_Free, layout->unknown_1fc.first);
    layout->unknown_1fc.first = NULL;
    layout->unknown_1fc.last = NULL;
    layout->unknown_1fc.end = NULL;

    CALL(Array_DestructEach, layout->unknown_fc, 0x10, 0x10, AT_Vector_Free);

    Vector *words = &layout->words;
    CALL_THIS(AT_Vector_FreeOwnedRange, words, words->first, words->last);
    CALL(Mem_Free, words->first);
    words->first = NULL;
    words->last = NULL;
    words->end = NULL;

    CALL(TextStyle_Destroy, &layout->current);
    CALL(TextStyle_Destroy, &layout->start);

    layout->vtbl = ADDR(TextLayoutRef_BaseVtable);
}
