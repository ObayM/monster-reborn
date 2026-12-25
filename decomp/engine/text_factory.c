/* Per language text layout factory */
#include "../types/text_layout.h"

/* runs two subsystem init/update steps in order */
GAME_FN(0x47b570, CDECLCALL, uint32_t, TextLayoutFactory_StaticInit, (void)) {
    CALL(TextLayoutFactory_ConstructRef, );
    return CALL(TextLayoutFactory_RegisterExit, );
}

/* static initializer: allocates a 4-byte object with a vtable and sets up a circular list head at TextLayout_FactoryRef */
GAME_FN(0x47b580, CDECLCALL, void, TextLayoutFactory_ConstructRef, (void)) {
    uint32_t *factory = (uint32_t *)CALL(Mem_Alloc, 4);
    if (factory != NULL) {
        *factory = ADDR(TextLayoutFactory_Vtable);
    } else {
        factory = NULL;
    }
    TextLayout_Factory = (uint32_t)factory;
    TextLayout_FactoryRef = ADDR(TextFactoryRef_Vtable);
    /* next and prev of the shared ref point at itself for now */
    FIELD(uint32_t, &TextLayout_FactoryRef, 0xc) = ADDR(TextLayout_FactoryRef);
    FIELD(uint32_t, &TextLayout_FactoryRef, 0x8) = ADDR(TextLayout_FactoryRef);
}

/* constructs a container node: allocates a 0x70-byte sentinel style and sets up a self-linked circular list head */
GAME_FN(0x47b5c0, STDCALL, void, TextLayoutFactory_CreateStyle, (uint32_t *self)) {
    uint32_t *style = (uint32_t *)CALL(Mem_Alloc, 0x70);
    if (style) {
        CALL_FAST(AT_TextStyle_Init, (uint32_t)style, 0);
        style[0] = ADDR(TextStyle_Vtable);
        style[4] = 0;
    }
    self[1] = (uint32_t)style;
    self[0] = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    self[3] = (uint32_t)self;
    self[2] = (uint32_t)self;
}

/* creates a text box and hands it out as a shared reference that owns it */
GAME_FN(0x47b640, STDCALL, uint32_t, TextLayoutFactory_CreateBox, (SharedRef *ref)) {
    TextBox *box = (TextBox *)CALL(Mem_Alloc, sizeof(TextBox));
    if (box) {
        CALL(TextLayout_Construct, &box->layout);
        CALL(Surface_Construct, &box->surface);
        box->layout.vtbl = ADDR(TextBox_Vtable);
    }
    ref->obj = box;
    ref->vtbl = ADDR(SharedRef_TextLayoutVtable);
    ref->prev = ref;
    ref->next = ref;
    return (uint32_t)ref;
}

/* registers the factory reference cleanup to run at exit */
GAME_FN(0x47b780, CDECLCALL, uint32_t, TextLayoutFactory_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_TextLayoutFactory_DestructRef);
}

/* destroys the global factory reference, once, on the first run */
GAME_FN(0x47b790, CDECLCALL, void, TextLayoutFactory_DestructRef, (void)) {
    if (!(TextLayoutFactory_InitFlags & 1)) {
        TextLayoutFactory_InitFlags |= 1;
        CALL(SharedRef_DestructTextFactory, &TextLayout_FactoryRef);
    }
}

/* puts the line-breaking rules for a language (0 has its own) into TextLayout_FactoryRef */
GAME_FN(0x47b7b0, CDECLCALL, void, TextLayoutFactory_SetLanguage, (int32_t language))
{
    if (language < 0 || language > 5) return;
    uint32_t *style = (uint32_t *)CALL(Mem_Alloc, 4);
    if (style) *style = language ? ADDR(TextLayoutFactory_Vtable) : ADDR(JapaneseTextFactory_Vtable);
    CALL_THIS(FIELD(uint32_t, TextLayout_FactoryRef, 4), ADDR(TextLayout_FactoryRef));
    if (!style) return;
    GAME_VAR(uint32_t *, ADDR(TextLayout_Factory)) = style;
    TextLayout_SelectedFactory = ADDR(TextLayout_FactoryRef);
    TextLayout_ActiveFactory = ADDR(TextLayout_FactoryRef);
}

/* shared-reference destructor: unlinks the reference, deleting the object when it was the only one left */
GAME_FN(0x47c240, THISCALL, void, SharedRef_DestructTextFactory, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = ADDR(TextFactoryRef_Vtable);
    if (next != NULL) {
        if (next == self) {
            CALL(Mem_Free, self->obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = 0;
            self->vtbl = ADDR(BaseRef_Vtable);
            return;
        }
        next->prev = self->prev;
        self->prev->next = self->next;
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = 0;
    self->vtbl = ADDR(BaseRef_Vtable);
}

GAME_DELETE(0x47c2a0, SharedRef_DeleteTextFactory, SharedRef_DestructTextFactory)
