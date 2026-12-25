#include "../types/image_list.h"
#include "../types/surface.h"

/* Loads the picture of one slot: makes a Surface, has it load the slot's file name, and applies the load options. */
GAME_FN(0x40ec00, THISCALL, uint32_t, ImageList_Load, (ImageList *self, uint32_t index)) {
    Vector *images = &self->images;
    OwnedPtr *slot = (OwnedPtr *)images->first + index;

    /* the original frame's own slot for the new pointer, which String_Construct also receives */
    uint32_t *new_ptr_slot = (uint32_t *)((uint8_t *)guest_frame() + 0x20);

    if (slot->owns != 0) {
        Surface *old_surface = (Surface *)CALL(OwnedPtr_Detach, slot);
        if (old_surface != NULL)
            VCALL(old_surface, SURFACE_DELETE, 1u);
    } else {
        slot->owns = 0;
        slot->ptr = NULL;
    }

    Surface *surface = (Surface *)CALL(Mem_Alloc, sizeof(Surface));
    *new_ptr_slot = (uint32_t)surface;
    if (surface != NULL)
        surface = (Surface *)CALL(Surface_Construct, surface);
    slot->ptr = surface;
    slot->owns = 1;

    const char *file_name_text = (const char *)FIELD(char *, (uint8_t *)self->names + index * 8, 0);

    /* the file name as a std::string, which the original kept in its own frame */
    uint32_t file_name[4];
    file_name[0] = ORIG_STACK(uint32_t, -0x14);
    file_name[1] = ORIG_STACK(uint32_t, -0x10);
    file_name[2] = ORIG_STACK(uint32_t, -0x0c);
    file_name[3] = ORIG_STACK(uint32_t, -0x08);

    CALL(String_Construct, (uint8_t *)file_name, file_name_text, (uint8_t *)new_ptr_slot);

    uint32_t ref = CALL(ImageList_GetSlot, (uint8_t *)images, index);
    Surface *loaded = (Surface *)CALL(SharedRef_GetObject, (SharedRef *)ref);
    uint32_t result = VCALL(loaded, SURFACE_LOAD_AND_REMEMBER,
                            file_name[0], file_name[1], file_name[2], file_name[3], 1u);

    if (self->has_load_options != 0) {
        Surface *fresh = (Surface *)((OwnedPtr *)self->images.first + index)->ptr;
        VCALL(fresh, SURFACE_SET_KEY_BYTES,
              self->load_option_a, self->load_option_b, self->load_option_c);
    }

    return result;
}
