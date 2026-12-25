#include "../types/deck_table.h"

static void RefVector_Free(Vector *refs) {
    CALL_THIS(AT_Vector_DestroyRefs, refs, refs->first, refs->last);
    CALL(Mem_Free, refs->first);
    refs->first = NULL;
    refs->last = NULL;
    refs->end = NULL;
}

/* leaves the ring of a shared pointer, the last one out deletes the object */
static void release_shared_inline(uint8_t *p) {
    uint32_t next = FIELD(uint32_t, p, 0x8);
    if (next != 0) {
        if (next == (uint32_t)(uintptr_t)p) {
            uint32_t obj = FIELD(uint32_t, p, 0x4);
            if (obj != 0) {
                uint8_t *objp = (uint8_t *)(uintptr_t)obj;
                uint32_t vtbl = FIELD(uint32_t, objp, 0x0);
                uint32_t fn = FIELD(uint32_t, (uint8_t *)(uintptr_t)vtbl, 0x0);
                CALL_THIS(fn, objp, 1);
            }
        } else {
            uint32_t prev = FIELD(uint32_t, p, 0xc);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)next, 0xc) = prev;
            /* both are read again, the store above may have moved them */
            uint32_t prev2 = *(volatile uint32_t *)(p + 0xc);
            uint32_t next2 = *(volatile uint32_t *)(p + 0x8);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)prev2, 0x8) = next2;
        }
        FIELD(uint32_t, p, 0xc) = 0;
        FIELD(uint32_t, p, 0x8) = 0;
    }
}

/* destructor of the deck editor screen: drops every row, the undo ring, the dialogs and the pictures */
GAME_FN(0x484090, THISCALL, uint32_t, DeckScreen_Destruct, (DeckTable *self)) {
    self->vtbl = ADDR(DeckTable_Vtable);

    RefVector_Free(&self->flying);

    uint8_t *outline = self->select_box.outline;
    CALL(Surface_Destruct, outline + 0xa0);
    Layout *outline_pictures = (Layout *)(outline + 0x14);
    CALL(String_Tidy, &outline_pictures->name, 1);
    CALL(ImageList_Destruct, outline_pictures);
    CALL(ScreenObject_Destruct, outline);

    RefVector_Free(&self->badges);

    self->side_counter.vtbl = ADDR(SideBalanceRef_Vtable);
    CALL(SharedRef_Release, &self->side_counter);
    self->side_counter.vtbl = ADDR(BaseRef_Vtable);

    self->dialog.vtbl = ADDR(PanelRef_Vtable);
    release_shared_inline((uint8_t *)&self->dialog);
    self->dialog.obj = NULL;
    self->dialog.vtbl = ADDR(BaseRef_Vtable);

    CALL(Array_DestructEach, &self->undo, sizeof(UndoStep), 9, AT_Vector_FreeEntries);
    CALL(Array_DestructEach, &self->type_ahead, sizeof(TypeAhead), 4, AT_NamedEntry_Destruct);
    CALL(Array_DestructEach, &self->counts, sizeof(Label), 8, AT_Label_Destruct);

    CALL(String_Tidy, &self->pictures.name, 1);
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], &self->pictures, 0x7fffffff);

    Vector *images = &self->pictures.list.images;
    CALL(OwnVec_DeleteAll, images);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, &self->pictures.list);

    CALL(Array_DestructEach, &self->shown, sizeof(Vector), 4, AT_Vector_DestroyAll);
    CALL(Array_DestructEach, &self->all, sizeof(Vector), 4, AT_Vector_DestroyAll);

    self->trunk_card.vtbl = ADDR(TileRef_Vtable);
    release_shared_inline((uint8_t *)&self->trunk_card);
    self->trunk_card.obj = NULL;
    self->trunk_card.vtbl = ADDR(BaseRef_Vtable);

    return CALL(Array_DestructEach, &self->rows, sizeof(Vector), 4, AT_Vector_DestroyAll);
}
