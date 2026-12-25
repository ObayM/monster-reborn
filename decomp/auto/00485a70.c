#include "../types/deck_table.h"

/* lets go of a shared reference and leaves it behind as an empty BaseRef */
static void ReleaseRef(SharedRef *ref, uint32_t owner_vtable)
{
    ref->vtbl = owner_vtable;
    CALL(SharedRef_Release, ref);
    ref->vtbl = ADDR(BaseRef_Vtable);
}

/* destroys the side deck screen: its deck table, dialogs, and the shared card art if it was the last user */
GAME_FN(0x485a70, THISCALL, void, SideDeckScreen_Destruct, (uint8_t *self)) {
    DeckTable *table = (DeckTable *)(self + 0x518);
    Layout *pictures = (Layout *)(self + 0x10);

    SharedRef *input = (SharedRef *)(self + 0x11e4);
    input->vtbl = ADDR(InputRef_Vtable);
    CALL(SharedRef_Unlink, input);
    input->vtbl = ADDR(BaseRef_Vtable);

    CALL(String_Tidy, self + 0x11d4, 1);
    CALL(ImageList_Destruct, self + 0x1158);
    CALL(ScreenObject_Destruct, self + 0x1148);

    CALL(Vector_DestroyAll, self + 0x1134);
    ReleaseRef((SharedRef *)(self + 0x1124), ADDR(PanelRef_Vtable));
    ReleaseRef((SharedRef *)(self + 0x1114), ADDR(FileWindowRef_Vtable));

    table->vtbl = ADDR(DeckTable_Vtable);
    CALL(Vector_DestroyAll, &table->flying);
    CALL(DashRect_Destruct, &table->select_box.outline);
    CALL(Vector_DestroyAll, &table->badges);

    ReleaseRef(&table->side_counter, ADDR(SideBalanceRef_Vtable));
    CALL(SharedRef_DestructPanel, &table->dialog);

    CALL(Array_DestructEach, (uint32_t)table->undo.steps, sizeof(UndoStep), 9, AT_Vector_FreeEntries);
    CALL(Array_DestructEach, (uint32_t)table->type_ahead, sizeof(TypeAhead), 4, AT_NamedEntry_Destruct);
    CALL(Array_DestructEach, (uint32_t)table->counts, sizeof(Label), 8, AT_Label_Destruct);

    CALL(Layout_Destruct, &table->pictures);
    CALL(Array_DestructEach, (uint32_t)table->shown, sizeof(SharedRef), 4, AT_Vector_DestroyAll);
    CALL(Array_DestructEach, (uint32_t)table->all, sizeof(SharedRef), 4, AT_Vector_DestroyAll);
    CALL(SharedRef_DestructTile, &table->trunk_card);
    CALL(Array_DestructEach, (uint32_t)table->rows, sizeof(SharedRef), 4, AT_Vector_DestroyAll);

    CALL(Surface_Destruct, self + 0x48c);

    CALL(Layout_Destruct, self + 0x400);
    CALL(Control_Destruct, self + 0x39c);
    CALL(Surface_Destruct, self + 0x31c);
    CALL(Layout_Destruct, self + 0x290);
    CALL(CardInfo_Destruct, self + 0xa0);

    FIELD(uint32_t, self, 0x9c) = ADDR(CardArt_Vtable);

    if (--CardArt_Users == 0) {
        if (CardArt_FullList) {
            VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        if (CardArt_MiniList) {
            VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }

    CALL(String_Tidy, &pictures->name, 1);
    CALL(ImageList_Destruct, &pictures->list);
    *(uint32_t *)self = ADDR(Screen_BaseVtable);
}
