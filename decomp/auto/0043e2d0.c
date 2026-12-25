#include "../types/popup.h"

/* constructs a duel-dialog button and initializes the shared dialog singleton on first use */
GAME_FN(0x43e2d0, THISCALL, uint32_t *, DialogButton_Construct,
        (DialogButton *self, uint32_t kind, uint32_t place_in_row))
{
    uint32_t stack_args[2];
    uint32_t previous_refs;

    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x04) = ADDR(MouseRef_Vtable);
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x20) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint8_t, self, 0x24) = 1;
    FIELD(uint8_t, self, 0x25) = 0;
    FIELD(uint8_t, self, 0x26) = 0;
    FIELD(uint32_t, self, 0x28) = 0;
    FIELD(uint32_t, self, 0x2c) = 0;
    FIELD(uint32_t, self, 0x30) = kind;
    FIELD(uint32_t, self, 0x34) = place_in_row;
    FIELD(uint32_t, self, 0x00) = ADDR(DialogButton_Vtable);

    stack_args[0] = kind;
    stack_args[1] = place_in_row;

    previous_refs = DialogButton_PictureRefs;
    DialogButton_PictureRefs = previous_refs + 1;

    if (previous_refs == 0) {
        uint8_t *allocated = (uint8_t *)(uintptr_t)CALL(Mem_Alloc, 0x8c);
        stack_args[1] = (uint32_t)(uintptr_t)allocated;

        if (allocated != 0) {
            CALL(ImageList_ConstructBase, allocated);
            CALL(Vector_Construct, allocated + 0x5c);
            FIELD(uint32_t, allocated, 0x00) = ADDR(ImageList_Vtable);
            FIELD(uint8_t, allocated, 0x6c) = 0;
            FIELD(uint32_t, allocated, 0x78) = 0;
            FIELD(uint32_t, allocated, 0x74) = 0;
            FIELD(uint32_t, allocated, 0x70) = 0;
            CALL(Vector_ConstructWithAlloc, allocated + 0x7c, (void *)&stack_args[0]);
            FIELD(uint32_t, allocated, 0x00) = ADDR(Layout_Vtable);
        } else {
            allocated = 0;
        }

        DialogButton_Pictures = (uint32_t)(uintptr_t)allocated;

        uint32_t file_name[4];
        uint32_t folder_name[4];
        uint32_t full_name[4];
        uint32_t file_name_result;
        uint32_t folder_name_result;
        uint32_t pictures_vtable;
        uint32_t load_pictures;

        file_name_result = CALL(String_Construct, file_name,
                                (const char *)STR(0x5eba50, "duel/dialog/button_?.txt"),
                                (void *)&stack_args[0]);
        folder_name_result = CALL(String_Construct, folder_name,
                                  (const char *)STR(0x5eb5e0, "Mege/y/"),
                                  (void *)&stack_args[1]);

        CALL(String_Concat, (void *)full_name, (void *)(uintptr_t)folder_name_result,
             (void *)(uintptr_t)file_name_result);

        pictures_vtable = FIELD(uint32_t, allocated, 0x00);
        load_pictures = *(uint32_t *)(uintptr_t)pictures_vtable;
        CALL_THIS(load_pictures, allocated, full_name[0], full_name[1], full_name[2], full_name[3]);

        CALL(String_Tidy, folder_name, 1);
        CALL(String_Tidy, file_name, 1);
    }

    {
        uint32_t mouse = CALL(Mouse_Get);
        uint32_t mouse_ref[4];

        stack_args[0] = (uint32_t)(uintptr_t)mouse_ref;
        mouse_ref[1] = mouse;
        mouse_ref[0] = ADDR(MouseRef_Vtable);
        mouse_ref[3] = 0;
        mouse_ref[2] = 0;
        CALL(Control_SetMouse, self, mouse_ref[0], mouse_ref[1], mouse_ref[2], mouse_ref[3]);
    }

    {
        uint8_t *pictures = (uint8_t *)(uintptr_t)DialogButton_Pictures;
        uint32_t picture_index;
        uint32_t manager;
        uint32_t manager_vtable;
        uint32_t manager_fn;

        picture_index = FIELD(uint32_t, self, 0x30) << 2;
        stack_args[0] = picture_index;

        manager = FIELD(uint32_t, pictures, 0x50);
        manager_vtable = *(uint32_t *)(uintptr_t)manager;
        manager_fn = *(uint32_t *)(uintptr_t)manager_vtable;
        CALL_THIS(manager_fn, (void *)(uintptr_t)manager, (void *)&stack_args[0]);

        {
            uint32_t pictures_vtable = FIELD(uint32_t, pictures, 0x00);
            uint32_t set_picture = *(uint32_t *)(uintptr_t)(pictures_vtable + 8u);
            uint32_t slot;
            uint32_t picture_slots;

            slot = stack_args[0];
            CALL_THIS(set_picture, pictures, slot, 0xffffffffu);

            picture_slots = FIELD(uint32_t, pictures, 0x28);
            slot = stack_args[0];
            *(uint32_t *)(uintptr_t)(picture_slots + slot * 4u) = 0;
        }
    }

    {
        uint32_t picture_index;
        uint8_t *pictures;
        uint32_t manager;
        uint32_t manager_vtable;
        uint32_t manager_fn;

        picture_index = (FIELD(uint32_t, self, 0x30) << 2) + 1u;
        pictures = (uint8_t *)(uintptr_t)DialogButton_Pictures;
        stack_args[0] = picture_index;

        manager = FIELD(uint32_t, pictures, 0x50);
        manager_vtable = *(uint32_t *)(uintptr_t)manager;
        manager_fn = *(uint32_t *)(uintptr_t)manager_vtable;
        CALL_THIS(manager_fn, (void *)(uintptr_t)manager, (void *)&stack_args[0]);

        {
            uint32_t pictures_vtable = FIELD(uint32_t, pictures, 0x00);
            uint32_t set_picture = *(uint32_t *)(uintptr_t)(pictures_vtable + 8u);
            uint32_t slot;
            uint32_t picture_slots;

            slot = stack_args[0];
            CALL_THIS(set_picture, pictures, slot, 0xffffffffu);

            picture_slots = FIELD(uint32_t, pictures, 0x28);
            slot = stack_args[0];
            *(uint32_t *)(uintptr_t)(picture_slots + slot * 4u) = 0;
        }
    }

    return (uint32_t *)self;
}
