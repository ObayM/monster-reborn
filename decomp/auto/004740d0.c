#include "../types/deck_windows.h"

/* which row of the button tables this notice kind and page use */
static uint32_t NoticeWindow_Row(NoticeWindow *self) {
    return self->panel.page + self->kind * 4u;
}

static int32_t NoticeWindow_ButtonCount(NoticeWindow *self) {
    return NoticeWindow_ButtonCounts[NoticeWindow_Row(self)];
}

/* rebuilds the panel's buttons for its kind and page, then glides the mouse pointer onto the chosen one */
GAME_FN(0x4740d0, THISCALL, void, NoticeWindow_ShowButtons, (NoticeWindow *self)) {
    Panel *panel = &self->panel;
    Vector *buttons = &panel->buttons;
    uint8_t *kept_end = (uint8_t *)CALL(Vector_AssignRefs, buttons->last, buttons->last, buttons->first);
    CALL(Vector_DestroyRefs, kept_end, buttons->last);
    buttons->last = kept_end;

    for (int32_t i = 0; i < NoticeWindow_ButtonCount(self); i++) {
        Button *button = &self->ok + i;
        uint32_t mouse = CALL(Panel_GetMouse, panel);
        uint32_t name_index = NoticeWindow_Row(self) + i;
        CALL(Button_Load, button, NoticeWindow_ButtonNames[name_index], ADDR(InputRef_Vtable), mouse, 0u, 0u);

        int32_t packed_position = *(int32_t *)(button->pictures.list.names + 4);
        VCALL(button, BUTTON_SET_POS, packed_position / 1000 + panel->x, packed_position % 1000 + panel->y);

        ((ScreenObject *)button)->layer = 0xbbc;
        button->enabled = 1;
        CALL(Panel_AddButton, panel, button);
        button->active = 0;
    }

    int32_t chosen = NoticeWindow_DefaultChoice[self->kind * 4];
    if (chosen == -1)
        return;

    Button *button = &self->ok + chosen;
    uint32_t slot = 0;
    VCALL(button->pictures.list.ref.obj, 0, &slot);
    VCALL(&button->pictures, 0x08, slot, 0xffffffffu);

    uint32_t *slot_users = FIELD(uint32_t *, button, 0x38);
    slot_users[slot] = 0;

    OwnedPtr *image = (OwnedPtr *)button->pictures.list.images.first + slot;
    int32_t width;
    int32_t height;
    VCALL(image->ptr, SURFACE_GET_SIZE, &width, &height);

    int32_t target_x = button->x + width / 2;
    int32_t target_y = button->y + height / 2;
    CALL(PointerGlide_Start, Pointer_Object, target_x, target_y);
}
