#include "../types/match.h"

/* points the mouse at the button belonging to one of the prize card pictures */
GAME_FN(0x445950, THISCALL, uint32_t, Prize_PointAtButton, (Prize *self, uint32_t button)) {
    uint32_t idx = button * 2 + 0xd;
    uint8_t *name_table = (uint8_t *)self->pictures.list.names;
    int32_t spot = (int32_t)(*(uint32_t *)(name_table + idx * 8 + 4) + *(uint32_t *)(name_table + 0x64));

    uint8_t *ref_object = self->pictures.list.ref.obj;
    uint32_t *ref_vtable = *(uint32_t **)ref_object;
    CALL_THIS(ref_vtable[0], ref_object, &idx);

    uint8_t *pictures = (uint8_t *)&self->pictures;
    uint32_t *pictures_vtable = *(uint32_t **)pictures;
    CALL_THIS(pictures_vtable[2], pictures, idx, 0xffffffffu);

    uint32_t *per_picture = FIELD(uint32_t *, self, 0x500);
    per_picture[idx] = 0;

    OwnedPtr *images = (OwnedPtr *)self->pictures.list.images.first;
    Surface *surface = images[idx].ptr;
    uint32_t *surface_vtable = *(uint32_t **)surface;
    uint32_t width = 0;
    uint32_t height = 0;
    CALL_THIS(surface_vtable[SURFACE_GET_SIZE / 4], surface, &width, &height);

    uint32_t x = (uint32_t)(spot / 1000 + (int32_t)width / 2);
    uint32_t y = (uint32_t)(spot % 1000 + (int32_t)height / 2);
    uint32_t edx_arg = (int32_t)height < 0 ? 0xffffffffu : 0u;
    return CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, edx_arg, x, y);
}
