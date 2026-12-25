#include "../types/card_album.h"
#include "../pictures.h"

/* draws the two page arrows: looks each one up in the scene layout and has a sink draw the page numbers beside them */
GAME_FN(0x47ebf0, THISCALL, void, CardAlbum_DrawPageArrows, (CardAlbum *self, uint32_t arg)) {
    if (self->has_older == 0)
        return;

    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *argslot = (uint32_t *)(frame + 0x10);
    uint32_t sink = arg;


    /* which picture of the left arrow to use, and the page numbers written with it */
    uint32_t left_arrow;
    if (self->filter == 0)
        left_arrow = 2;
    else
        left_arrow = (uint32_t)(self->pointed == ALBUM_NEWEST);

    uint8_t *names = (uint8_t *)self->pictures.list.names;
    int32_t left_value = FIELD(int32_t, names, left_arrow * 8 + 0x6c);

    uint32_t *reply = (uint32_t *)(frame + 0x4);
    reply[0] = left_arrow + 13;
    reply[1] = (uint32_t)left_value;

    void *scene = self->pictures.list.ref.obj;
    VCALL(scene, 0, reply);

    uint32_t picture = reply[0];
    Layout *pictures = &self->pictures;
    VCALL(pictures, 8, picture, 0xffffffffu);

    uint32_t picture_index = reply[0];
    uint8_t *per_picture = (uint8_t *)FIELD(uint32_t, pictures, 0x28);
    FIELD(uint32_t, per_picture, picture_index * 4) = 0;

    int32_t remainder = left_value % 1000;
    uint32_t sink_vtbl = FIELD(uint32_t, (uint8_t *)sink, 0);
    *argslot = sink_vtbl;
    int32_t quotient = left_value / 1000;

    uint8_t *images = (uint8_t *)FIELD(uint32_t, pictures, 0x60);
    uint32_t surface_index = reply[0];
    uint32_t surface = FIELD(uint32_t, images, surface_index * 8 + 4);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)*argslot, 0xc), (uint8_t *)sink,
              surface, (uint32_t)quotient, (uint32_t)remainder, 0u, 0u, 0u);

    /* the same for the right arrow */
    uint32_t right_arrow;
    if (self->filter != 0)
        right_arrow = 2;
    else
        right_arrow = (uint32_t)(self->pointed == ALBUM_ALL);

    uint32_t entry = right_arrow + 16;
    names = (uint8_t *)self->pictures.list.names;
    *argslot = entry;
    int32_t right_value = FIELD(int32_t, names, entry * 8 + 4);

    scene = pictures->list.ref.obj;
    VCALL(scene, 0, argslot);

    uint32_t right_picture = *argslot;
    VCALL(pictures, 8, right_picture, 0xffffffffu);

    uint32_t right_picture_index = *argslot;
    uint8_t *right_per_picture = (uint8_t *)FIELD(uint32_t, pictures, 0x28);
    FIELD(uint32_t, right_per_picture, right_picture_index * 4) = 0;

    int32_t right_remainder = right_value % 1000;
    uint8_t *right_images = (uint8_t *)FIELD(uint32_t, pictures, 0x60);
    uint32_t right_sink_vtbl = FIELD(uint32_t, (uint8_t *)sink, 0);
    int32_t right_quotient = right_value / 1000;

    uint32_t right_surface_index = *argslot;
    uint32_t right_surface = FIELD(uint32_t, right_images, right_surface_index * 8 + 4);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)right_sink_vtbl, 0xc), (uint8_t *)sink,
              right_surface, (uint32_t)right_quotient, (uint32_t)right_remainder, 0u, 0u, 0u);
}
