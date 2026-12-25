#include "../types/button.h"

/* Loads the button's pictures from the layout "Mege/y/" + name, sets its position from a timer
 * in the picture list, and hands a copy of the caller's input reference over to it. */
GAME_FN(0x462430, THISCALL, void, Button_Load, (Button *self, const char *name, uint32_t input_vtbl, uint32_t input_obj, uint32_t input_next, uint32_t input_prev)) {
    /* input_vtbl..input_prev are a SharedRef to the input object, passed by value */
    volatile uint32_t *input = STACK_ARGS(uint32_t, 1);
    uint32_t name_str[4], folder_str[4], path_str[4];
    volatile uint32_t ref[4];
    uint8_t alloc;

    uint32_t name_string = CALL(String_Construct, name_str, name, &name);
    uint32_t folder_string = CALL(String_Construct, folder_str, STR(0x5eb5e0, "Mege/y/"), &alloc);
    CALL(String_Concat, path_str, folder_string, name_string);

    {
        uint32_t pictures = (uint32_t)&self->pictures;
        uint32_t vtbl = *(volatile uint32_t *)pictures;
        uint32_t load = *(volatile uint32_t *)vtbl;
        CALL_THIS(load, pictures, path_str[0], path_str[1], path_str[2], path_str[3]);
    }

    CALL(String_Tidy, folder_str, 1);
    CALL(String_Tidy, name_str, 1);

    {
        uint32_t list = *(volatile uint32_t *)&self->pictures.list.names;
        int32_t ms = *(volatile int32_t *)(list + 4);
        self->x = ms / 1000;
    }
    {
        uint32_t list = *(volatile uint32_t *)&self->pictures.list.names;
        int32_t ms = *(volatile int32_t *)(list + 4);
        self->y = ms % 1000;
    }

    /* join the input reference's ring of users with our own copy */
    ref[0] = ADDR(InputRef_Vtable);
    if (input[2] != 0) {
        ref[2] = (uint32_t)input;
        ref[3] = input[3];
        *(volatile uint32_t *)(input[3] + 8) = (uint32_t)ref;
        input[3] = (uint32_t)ref;
    } else {
        ref[2] = 0;
        ref[3] = 0;
    }
    ref[1] = input[1];

    {
        uint32_t vtbl = *(volatile uint32_t *)self;
        uint32_t set_input = *(volatile uint32_t *)(vtbl + 0x20);
        CALL_THIS(set_input, self, ref[0], ref[1], ref[2], ref[3]);
    }

    /* the caller's temporary becomes a plain InputRef and leaves the ring again */
    input[0] = ADDR(InputRef_Vtable);
    {
        uint32_t next = input[2];
        if (next != 0) {
            if (next == (uint32_t)input) {
                uint32_t obj = input[1];
                if (obj != 0) {
                    uint32_t obj_vtbl = *(volatile uint32_t *)obj;
                    uint32_t release = *(volatile uint32_t *)(obj_vtbl + 0x24);
                    CALL_THIS(release, obj, 1);
                }
            } else {
                *(volatile uint32_t *)(next + 0xc) = input[3];
                uint32_t prev = input[3];
                *(volatile uint32_t *)(prev + 8) = input[2];
            }
        }
    }
}
