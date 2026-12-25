/* Pointer to a text layout */
#include "../types/card_info.h"
#include "../types/text_layout.h"

/* sets the object's vtable pointer to the base class's */
GAME_FN(0x41aed0, THISCALL, void, TextLayoutRef_DestructBase, (TextLayoutRef *self)) {
    self->vtbl = ADDR(TextLayoutRef_BaseVtable);
}

/* constructor: set vtable and optionally free the object */
GAME_FN(0x41aee0, THISCALL, uint32_t, TextLayoutRef_DeleteBase, (TextLayoutRef *self, uint8_t flags)) {
    self->vtbl = ADDR(TextLayoutRef_BaseVtable);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}

/* calls slot 0 of the object the global factory points at with the style, returns the style */
GAME_FN(0x41af00, CDECLCALL, uint32_t, TextLayout_CreateStyle, (TextStyle *style)) {
    void *obj = GAME_VAR(void *, ADDR(TextLayout_Factory));
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, style);
    return (uint32_t)style;
}

/* forwards one argument to virtual method slot 1 of the layout object the ref holds */
GAME_FN(0x41af20, THISCALL, uint32_t, TextLayoutRef_Create, (TextLayoutRef *self, uint32_t arg)) {
    void *obj = self->layout.obj;
    return CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 4), obj, arg);
}

/* tail-jumps to vtable slot 0x8 of the layout object the ref holds */
GAME_FN(0x41af30, THISCALL, uint32_t, TextLayoutRef_DeleteTarget, (TextLayoutRef *self)) {
    void *obj = self->layout.obj;
    uint32_t vtbl = FIELD(uint32_t, obj, 0);
    uint32_t fn = FIELD(uint32_t, vtbl, 0x8);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, obj);
}

/* tail-jumps to vtable slot 0xc of the layout object the reference holds */
GAME_FN(0x41af40, THISCALL, uint32_t, TextLayoutRef_CopyFrom, (TextLayoutRef *self)) {
    void *obj = self->layout.obj;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0xc);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, obj);
}

/* forwards a value to vtable slot 0x10 of the layout object the reference holds */
GAME_FN(0x41AF50, THISCALL, uint32_t, TextLayoutRef_GetStyle, (TextLayoutRef *self, uint32_t param)) {
    void *obj = self->layout.obj;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x10);
    return CALL_THIS(fn, obj, param);
}

/* tail-jumps to vtable slot 0x14 of the layout object the reference holds */
GAME_FN(0x41af60, THISCALL, uint32_t, TextLayoutRef_ArrangeRows, (TextLayoutRef *self)) {
    void *obj = self->layout.obj;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x14);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, obj);
}

/* tail-jumps to vtable slot 0x20 of the layout object the reference holds */
GAME_FN(0x41af70, THISCALL, uint32_t, TextLayoutRef_HasText, (TextLayoutRef *self)) {
    void *obj = self->layout.obj;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x20);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, obj);
}

/* forwards three arguments to vtable slot 0x24 of the layout object the reference holds */
GAME_FN(0x41af80, THISCALL, uint32_t, TextLayoutRef_Commit,
        (TextLayoutRef *self, uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    void *obj = self->layout.obj;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x24);
    return CALL_THIS(fn, obj, arg1, arg2, arg3);
}

GAME_DELETE(0x41afa0, TextLayoutRef_Delete, TextLayoutRef_Destruct)

/* lets go of the shared object the reference holds, then puts the reference and its owner back to their base state */
GAME_FN(0x41afc0, THISCALL, void, TextLayoutRef_Destruct, (TextLayoutRef *self)) {
    SharedRef *ref = &self->layout;

    ref->vtbl = ADDR(SharedRef_TextLayoutVtable);

    if (ref->next != 0) {
        if (ref->next == ref) {
            if (ref->obj != 0) {
                uint32_t fn = **(uint32_t **)ref->obj;
                CALL_THIS(fn, ref->obj, 1);
            }
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
        ref->prev = 0;
        ref->next = 0;
    }

    ref->obj = 0;
    ref->vtbl = ADDR(BaseRef_Vtable);
    self->vtbl = ADDR(TextLayoutRef_BaseVtable);
}
