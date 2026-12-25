#include "../types/list_screen.h"
#include "../pictures.h"

/* Moves the focus to the list, the name box or one of the buttons, and the mouse pointer onto it.
 * part picks the element and flag says whether the focus is gained; both also serve as slots for out values. */
GAME_FN(0x472260, THISCALL, void, ListScreen_SetFocus, (ListScreen *self, uint32_t part, uint32_t gained)) {
    union {              /* a std::string built by hand: alloc byte, text, length, room */
        String string;
        uint32_t word[4];
    } copy;
    SharedRef picked;    /* the name the pointer is on in the list */
    uint32_t x, y;

    switch (part) {
    case 0:     /* the list */
        if ((uint8_t)gained != 0) {
            CALL(ListScreen_TakeChosenName, self);
            self->name.active = 0;
            return;
        }
        CALL(ListScreen_GetPointedName, self, &picked);
        if (picked.obj == NULL) {
            picked.vtbl = ADDR(StringRef_Vtable);
            CALL(SharedRef_ReleaseString, &picked);
            return;
        }
        {
            uint32_t source = CALL(SharedRef_GetObject, &picked);

            copy.string.alloc = *(uint8_t *)source;
            CALL(String_Tidy, &copy, 0);
            CALL(String_AssignSub, &copy, source, 0, String_NoPosition);
            /* the String goes on by value, as four words */
            CALL(ListScreen_SetName, self, copy.word[0], copy.word[1], copy.word[2], copy.word[3]);
            self->chosen_row = CALL(ListScreen_RowAtPointer, self);
            self->focus = 0;
            picked.vtbl = ADDR(StringRef_Vtable);
            CALL(SharedRef_ReleaseString, &picked);
            self->name.active = 0;
        }
        return;

    case 1:     /* the name box */
        if ((uint8_t)gained == 0) {
            uint32_t mouse = self->panel.mouse;
            uint32_t vtbl = FIELD(uint32_t, mouse, 0);
            /* the out values land in the argument slots */
            CALL_THIS(FIELD(uint32_t, vtbl, 4), mouse, &gained, &part);
            CALL(TextInput_SetCursorAt, &self->name, gained - self->left);
            self->focus = 1;
            self->name.active = 1;
            return;
        }
        self->name.cursor = self->name.text.length;
        {
            Surface *picture = (Surface *)CALL(ImageList_Get, &self->panel.pictures, 1);
            uint32_t vtbl = FIELD(uint32_t, picture, 0);

            CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_GET_SIZE), picture, &gained, &x);
            CALL(Panel_GetPosition, &self->panel, &part, &y);
            {
                uint32_t spot_x = part - (uint32_t)((int32_t)gained / 2) + 0x3c;
                uint32_t spot_y = y + 0xd0;
                CALL(PointerGlide_Start, Pointer_Object, spot_x, spot_y);
            }
            self->name.active = 1;
        }
        return;

    case 2:     /* the OK button */
        {
            Surface *picture = (Surface *)CALL(ImageList_Get, &self->ok.pictures, 0);
            uint32_t vtbl = FIELD(uint32_t, picture, 0);
            uint32_t spot_x, spot_y;

            CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_GET_SIZE), picture, &gained, &part);
            spot_x = self->ok.x + (uint32_t)((int32_t)gained / 2);
            spot_y = self->ok.y + (uint32_t)((int32_t)part / 2);
            CALL(PointerGlide_Start, Pointer_Object, spot_x, spot_y);
            self->name.active = 0;
            self->focus = 2;
        }
        return;

    case 3:     /* the cancel button */
        {
            Surface *picture = (Surface *)CALL(ImageList_Get, &self->cancel.pictures, 0);
            uint32_t vtbl = FIELD(uint32_t, picture, 0);
            uint32_t spot_x, spot_y;

            CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_GET_SIZE), picture, &x, &y);
            spot_x = self->cancel.x + (uint32_t)((int32_t)x / 2);
            spot_y = self->cancel.y + (uint32_t)((int32_t)y / 2);
            CALL(PointerGlide_Start, Pointer_Object, spot_x, spot_y);
            self->name.active = 0;
            self->focus = 3;
        }
        return;

    default:
        return;
    }
}
