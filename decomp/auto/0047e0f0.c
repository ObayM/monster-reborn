#include "../types/card_album.h"
#include "../pictures.h"

/* moves the pointer onto one of the pictures of the list scene; the layout's name table
 * stores each picture's place packed behind its file name as x * 1000 + y */
GAME_FN(0x47e0f0, THISCALL, uint32_t, CardAlbum_PointAtButton, (CardAlbum *self, uint32_t button)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *index_slot = (uint32_t *)(frame + 0x14);
    int32_t *width_out = (int32_t *)(frame + 0x8);
    int32_t *height_out = (int32_t *)(frame + 0xc);

    uint8_t *name_table = (uint8_t *)self->pictures.list.names;
    int32_t packed = FIELD(int32_t, name_table, button * 8 + 4);

    /* the shared list object turns the button number into an index into its arrays */
    uint8_t *shared = (uint8_t *)self->pictures.list.ref.obj;
    *index_slot = button;
    VCALL(shared, 0, index_slot);
    uint32_t index = *index_slot;

    VCALL(&self->pictures, 8, index, 0xffffffffu);

    uint8_t *array = FIELD(uint8_t *, &self->pictures, 0x28);
    FIELD(uint32_t, array, index * 4) = 0;

    uint8_t *entry_table = FIELD(uint8_t *, &self->pictures, 0x60);
    uint8_t *picture = FIELD(uint8_t *, entry_table, index * 8 + 4);
    VCALL(picture, SURFACE_GET_SIZE, width_out, height_out);
    int32_t width = *width_out;
    int32_t height = *height_out;

    int32_t x = packed / 1000 + width / 2;
    int32_t y = packed % 1000 + height / 2;

    uint32_t height_negative = (height < 0) ? 0xffffffffu : 0u;
    return CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, height_negative, (uint32_t)x, (uint32_t)y);
}
