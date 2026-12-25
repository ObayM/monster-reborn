#include "../types/asset_list.h"
#include "../types/button.h"

/* Loads the button's pictures from the layout "Mege/y/" + name, takes its position from the first entry
 * of the list and passes the input reference on to it. */
GAME_FN(0x462430, THISCALL, void, Button_Load,
    (Button *self, const char *name, uint32_t input_vtbl, uint32_t input_obj, uint32_t input_next,
     uint32_t input_prev)) {
    /* input_vtbl to input_prev are a SharedRef passed by value */
    volatile SharedRef *input = STACK_ARGS(SharedRef, 1);
    uint32_t name_string[4], folder[4], path[4];
    volatile uint32_t ref[4];
    uint8_t alloc;

    uint32_t file = CALL(String_Construct, name_string, name, &name);
    uint32_t directory = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &alloc);
    CALL(String_Concat, path, directory, file);
    {
        Layout *pictures = &self->pictures;
        VCALL(pictures, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);
    }
    CALL(String_Tidy, folder, 1);
    CALL(String_Tidy, name_string, 1);

    self->x = (*(AssetEntry *volatile *)&self->pictures.list.names)->priority / 1000;
    self->y = (*(AssetEntry *volatile *)&self->pictures.list.names)->priority % 1000;

    /* join the input reference's ring of users with our own copy */
    ref[0] = ADDR(InputRef_Vtable);
    if (input->next) {
        ref[2] = (uint32_t)input;
        ref[3] = (uint32_t)input->prev;
        input->prev->next = (SharedRef *)ref;
        input->prev = (SharedRef *)ref;
    } else {
        ref[2] = 0;
        ref[3] = 0;
    }
    ref[1] = (uint32_t)input->obj;
    {
        uint32_t slot = BUTTON_SET_INPUT;
        VCALL(self, slot, ref[0], ref[1], ref[2], ref[3]);
    }

    /* the destructor of the reference that came in */
    input->vtbl = ADDR(InputRef_Vtable);
    uint32_t next = FIELD(volatile uint32_t, input, 0x08);
    if (next) {
        if (next == (uint32_t)input) {
            void *mouse = input->obj;
            if (mouse)
                VCALL(mouse, 0x24, 1);
        } else {
            ((SharedRef *)next)->prev = input->prev;
            SharedRef *prev = input->prev;
            prev->next = input->next;
        }
    }
}
