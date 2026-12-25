#include "../types/deck_windows.h"

/* loads the buttons of the window's kind, then moves the mouse pointer onto one of the loaded pictures */
GAME_FN(0x473800, THISCALL, uint32_t, QuestionWindow_ShowButtons, (QuestionWindow *self, uint32_t kind)) {
    Vector *buttons = &self->panel.buttons;
    uint8_t *last = buttons->last;
    uint8_t *first = buttons->first;
    uint32_t moved = CALL(Vector_AssignRefs, last, last, first);

    CALL_THIS(AT_Vector_DestroyRefs, buttons, moved, buttons->last);
    buttons->last = (uint8_t *)moved;

    int32_t i;
    for (i = 0; i < QuestionWindow_ButtonCounts[kind]; i++) {
        Button *button = &self->buttons[i];
        uint32_t mouse = CALL(Panel_GetMouse, self);

        CALL(Button_Load, button, QuestionWindow_ButtonFiles[2 * kind + i], ADDR(InputRef_Vtable), mouse, 0, 0);

        int32_t placement = FIELD(int32_t, button->pictures.list.names, 4);
        int32_t offset_x = placement / 1000;
        int32_t offset_y = placement % 1000;
        VCALL(button, BUTTON_SET_POS, self->panel.x + offset_x, self->panel.y + offset_y);

        FIELD(uint32_t, button, 0xc) = 0xbbc;
        button->enabled = 1;
        CALL(Panel_AddButton, self, button);
        button->active = 0;
    }

    /* the size starts as the loop counter and the index as zero, in the original too */
    int32_t width = i;
    int32_t height;
    int32_t index = 0;

    Layout *pictures = &self->buttons[0].pictures;
    void *list_object = pictures->list.ref.obj;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, list_object, 0), 0), list_object, &index);

    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, pictures, 0), 8), pictures, index, -1);

    FIELD(uint32_t, FIELD(uint32_t, pictures, 0x28), index * 4u) = 0;

    Surface *surface = ((OwnedPtr *)pictures->list.images.first)[index].ptr;
    VCALL(surface, SURFACE_GET_SIZE, &width, &height);

    return CALL(PointerGlide_Start, Pointer_Object, self->buttons[0].x + width / 2, self->buttons[0].y + height / 2);
}
