#include "../types/deck_windows.h"

/* rebuilds the panel's buttons for its kind and page, then glides the mouse pointer onto the chosen one */
GAME_FN(0x4740d0, THISCALL, void, NoticeWindow_ShowButtons, (NoticeWindow *self)) {
    Panel *panel = &self->panel;
    Vector *buttons = &panel->buttons;
    SharedRef *new_end = (SharedRef *)CALL(Vector_AssignRefs, buttons->last, buttons->last, buttons->first);
    SharedRef *old_end = (SharedRef *)buttons->last;
    CALL(Vector_DestroyRefs, new_end, old_end);
    buttons->last = (uint8_t *)new_end;

    uint32_t index = panel->page + self->kind * 4u;
    int32_t count = *(int32_t *)(ADDR(NoticeWindow_ButtonCounts) + index * 4u);
    for (int32_t i = 0; i < count; i++) {
        Button *button = &self->ok + i;
        uint32_t mouse = CALL(Panel_GetMouse, panel);
        index = panel->page + self->kind * 4u;
        const char *name = (const char *)*(uint32_t *)(ADDR(NoticeWindow_ButtonNames) + (index + i) * 4u);
        CALL(Button_Load, button, name, ADDR(InputRef_Vtable), mouse, 0u, 0u);

        int32_t packed = *(int32_t *)((uint32_t *)button->pictures.list.names + 1);
        VCALL(button, BUTTON_SET_POS, packed / 1000 + panel->x, packed % 1000 + panel->y);

        FIELD(uint32_t, button, 0x0c) = 0xbbc;
        button->enabled = 1;
        CALL(Panel_AddButton, panel, button);
        button->active = 0;

        index = panel->page + self->kind * 4u;
        count = *(int32_t *)(ADDR(NoticeWindow_ButtonCounts) + index * 4u);
    }

    int32_t chosen = *(int32_t *)(ADDR(NoticeWindow_DefaultChoice) + self->kind * 16u);
    if (chosen == -1)
        return;

    Button *button = &self->ok + chosen;
    uint32_t slot = 0;
    void *lookup = (void *)button->pictures.list.ref.obj;
    CALL_THIS(*(uint32_t *)*(uint32_t *)lookup, lookup, &slot);
    VCALL(&button->pictures, 0x08, slot, 0xffffffffu);

    uint32_t *counts = (uint32_t *)FIELD(uint32_t, button, 0x38);
    counts[slot] = 0;

    OwnedPtr *image = (OwnedPtr *)button->pictures.list.images.first + slot;
    int32_t width;
    int32_t height;
    VCALL((Surface *)image->ptr, SURFACE_GET_SIZE, &width, &height);

    int32_t px = button->x + width / 2;
    int32_t py = button->y + height / 2;
    CALL(PointerGlide_Start, Pointer_Object, px, py);
}
