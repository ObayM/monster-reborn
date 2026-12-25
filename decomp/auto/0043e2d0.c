#include "../types/asset_list.h"
#include "../pictures.h"
#include "../types/popup.h"

/* builds a dialog button, the first one also loads the pictures all of them share */
GAME_FN(0x43e2d0, THISCALL, uint32_t *, DialogButton_Construct,
        (DialogButton *self, uint32_t kind, uint32_t place_in_row)) {
    uint32_t scratch[2]; /* the empty allocators of the constructors, then the picture number */

    SharedRef *game = &self->control.game;
    game->obj = NULL;
    game->vtbl = ADDR(MouseRef_Vtable);
    game->prev = NULL;
    game->next = NULL;
    self->control.y = 0;
    self->control.x = 0;
    self->control.origin_y = 0;
    self->control.origin_x = 0;
    self->unknown_24 = 1;
    self->held = 0;
    self->pressed = 0;
    self->hover_time = 0;
    self->press_time = 0;
    self->kind = kind;
    self->unknown_34 = place_in_row;
    self->control.vtbl = ADDR(DialogButton_Vtable);

    scratch[0] = kind;
    scratch[1] = place_in_row;

    uint32_t users = DialogButton_PictureRefs;
    DialogButton_PictureRefs = users + 1;

    if (users == 0) {
        Layout *loaded = (Layout *)CALL(Mem_Alloc, 0x8c);
        scratch[1] = (uint32_t)loaded;

        if (loaded) {
            CALL(ImageList_ConstructBase, loaded);
            CALL(Vector_Construct, &loaded->list.images);
            loaded->list.vtbl = ADDR(ImageList_Vtable);
            loaded->list.has_load_options = 0;
            loaded->list.load_option_c = 0;
            loaded->list.load_option_b = 0;
            loaded->list.load_option_a = 0;
            CALL(Vector_ConstructWithAlloc, &loaded->name, &scratch[0]);
            loaded->list.vtbl = ADDR(Layout_Vtable);
        } else {
            loaded = NULL;
        }

        DialogButton_Pictures = (uint32_t)loaded;

        String file_name, folder_name;
        uint32_t path[4];
        uint32_t file = CALL(String_Construct, &file_name, STR(0x5eba50, "duel/dialog/button_?.txt"), &scratch[0]);
        uint32_t folder = CALL(String_Construct, &folder_name, STR(0x5eb5e0, "Mege/y/"), &scratch[1]);
        CALL(String_Concat, path, folder, file);
        VCALL(loaded, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);

        CALL(String_Tidy, &folder_name, 1);
        CALL(String_Tidy, &file_name, 1);
    }

    uint32_t mouse = CALL(Mouse_Get);
    SharedRef mouse_ref;
    scratch[0] = (uint32_t)&mouse_ref;
    mouse_ref.obj = (void *)mouse;
    mouse_ref.vtbl = ADDR(MouseRef_Vtable);
    mouse_ref.prev = NULL;
    mouse_ref.next = NULL;
    CALL(Control_SetMouse, self, mouse_ref.vtbl, mouse_ref.obj, mouse_ref.next, mouse_ref.prev);

    void *pictures = (void *)DialogButton_Pictures;
    scratch[0] = self->kind << 2;
    picture(pictures, (int *)&scratch[0]);
    scratch[0] = (self->kind << 2) + 1;
    picture((void *)DialogButton_Pictures, (int *)&scratch[0]);

    return (uint32_t *)self;
}
