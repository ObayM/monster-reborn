#include "../types/list_screen.h"

static void ReleaseRef(SharedRef *ref, uint32_t vtable)
{
    ref->vtbl = vtable;
    CALL(SharedRef_Release, ref);
    ref->vtbl = ADDR(BaseRef_Vtable);
}

/* Destroys the list screen and everything it holds. */
GAME_FN(0x448400, THISCALL, uint32_t, ListScreen_Destruct, (ListScreen *self)) {
    self->panel.base.vtbl = ADDR(ListScreen_Vtable);

    ReleaseRef(&self->warning, ADDR(PanelRef_Vtable));
    ReleaseRef(&self->notice, ADDR(NoticeWindowRef_Vtable));
    ReleaseRef(&self->question, ADDR(QuestionWindowRef_Vtable));

    ReleaseRef(&self->unknown_f98.layout, ADDR(SharedRef_TextLayoutVtable));
    self->unknown_f98.vtbl = ADDR(TextLayoutRef_BaseVtable);
    ReleaseRef(&self->list_text.layout, ADDR(SharedRef_TextLayoutVtable));
    self->list_text.vtbl = ADDR(TextLayoutRef_BaseVtable);

    CALL(SharedRef_DestructInput, &self->cancel.input);
    CALL(Layout_Destruct, &self->cancel.pictures);
    CALL(ScreenObject_Destruct, (uint32_t *)&self->cancel);

    CALL(SharedRef_DestructInput, &self->ok.input);
    CALL(Layout_Destruct, &self->ok.pictures);
    CALL(ScreenObject_Destruct, (uint32_t *)&self->ok);

    ReleaseRef(&self->unknown_de4, ADDR(TextLayoutRef_BaseVtable) + 0x28);
    ReleaseRef(&self->style, ADDR(TextLayoutRef_BaseVtable) + 0x28);

    CALL(Vector_DestroyAll, &self->names);

    CALL(TextInput_Destruct, &self->name.keyboard);
    CALL(TextSprite_Destruct, (uint32_t *)&self->name.sprite);
    CALL(Vector_Free, &self->name.cursor_x);
    CALL(String_Tidy, &self->name.text, 1);
    CALL(String_Tidy, &self->unknown_298, 1);
    CALL(String_Tidy, &self->folder, 1);

    CALL(Mem_Free, self->widths.first);
    self->widths.first = NULL;
    self->widths.last = NULL;
    self->widths.end = NULL;
    CALL(Surface_Destruct, &self->sheet);

    Control *scroll = (Control *)self->scroll;
    CALL(Layout_Destruct, (Layout *)((uint8_t *)scroll + 0x64));
    scroll->vtbl = ADDR(Control_Vtable);
    CALL(SharedRef_DestructMouse, &scroll->game);

    return CALL(UiObject_Destruct, (uint8_t *)self);
}
