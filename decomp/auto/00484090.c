#include "../types/deck_table.h"

/* frees one vector of shared references and empties it */
static void destroy_ref_vector(Vector *vec) {
    CALL_THIS(AT_Vector_DestroyRefs, vec, vec->first, vec->last);
    CALL(Mem_Free, vec->first);
    vec->first = NULL;
    vec->last = NULL;
    vec->end = NULL;
}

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

    destroy_ref_vector(&self->flying);

    uint8_t *preview = self->select_box.outline;
    CALL(Surface_Destruct, preview + 0xa0);
    Layout *preview_pictures = (Layout *)(preview + 0x14);
    CALL(String_Tidy, &preview_pictures->name, 1);
    CALL(ImageList_Destruct, preview_pictures);
    CALL(ScreenObject_Destruct, preview);

    destroy_ref_vector(&self->badges);

    uint8_t *side_counter = (uint8_t *)&self->side_counter;
    FIELD(uint32_t, side_counter, 0x0) = ADDR(SideBalanceRef_Vtable);
    CALL(SharedRef_Release, side_counter);
    FIELD(uint32_t, side_counter, 0x0) = ADDR(BaseRef_Vtable);

    uint8_t *dialog = (uint8_t *)&self->dialog;
    FIELD(uint32_t, dialog, 0x0) = ADDR(PanelRef_Vtable);
    release_shared_inline(dialog);
    FIELD(uint32_t, dialog, 0x4) = 0;
    FIELD(uint32_t, dialog, 0x0) = ADDR(BaseRef_Vtable);

    CALL(Array_DestructEach, &self->undo, 0x18, 9, AT_Vector_FreeEntries);
    CALL(Array_DestructEach, &self->type_ahead, 0x1c, 4, AT_NamedEntry_Destruct);
    CALL(Array_DestructEach, &self->counts, 0xd8, 8, AT_Label_Destruct);

    CALL(String_Tidy, &self->pictures.name, 1);
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures, 0x7fffffff);

    Vector *images = &self->pictures.list.images;
    CALL(OwnVec_DeleteAll, images);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, &self->pictures.list);

    CALL(Array_DestructEach, &self->shown, 0x10, 4, AT_Vector_DestroyAll);
    CALL(Array_DestructEach, &self->all, 0x10, 4, AT_Vector_DestroyAll);

    uint8_t *trunk_card = (uint8_t *)&self->trunk_card;
    FIELD(uint32_t, trunk_card, 0x0) = ADDR(TileRef_Vtable);
    release_shared_inline(trunk_card);
    FIELD(uint32_t, trunk_card, 0x4) = 0;
    FIELD(uint32_t, trunk_card, 0x0) = ADDR(BaseRef_Vtable);

    return CALL(Array_DestructEach, &self->rows, 0x10, 4, AT_Vector_DestroyAll);
}
