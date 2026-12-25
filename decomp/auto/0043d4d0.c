#include "../types/card_pile.h"
#include "../pictures.h"
#include "../types/surface.h"

static void *BanishedPile_Picture(Layout *pictures, uint32_t number, uint32_t *slot)
{
    void *shared = pictures->list.ref.obj;
    uint32_t *table = FIELD(uint32_t *, shared, 0);
    *slot = number;
    CALL_THIS(table[0], shared, slot);
    uint32_t index = *slot;
    VCALL(pictures, 0x08, index, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[index] = 0;
    return ((OwnedPtr *)pictures->list.images.first)[index].ptr;
}

/* is the point on an opaque pixel of the banished pile's picture? */
GAME_FN(0x43d4d0, THISCALL, uint32_t, BanishedPile_PointAt, (Pile *self, uint32_t x, uint32_t y)) {
    int32_t width = 0;
    int32_t height = 0;
    uint32_t slot;
    if (self->count == 0) {
        return 0;
    }

    uint16_t spot = self->spot;
    uint64_t middle = CALL64(Place_GetZonePos, spot & 1, (spot >> 1) & 0x1f, 0);
    uint32_t middle_x = (uint32_t)middle;
    uint32_t middle_y = (uint32_t)(middle >> 32);
    uint32_t number = (((~Duel_Seats) & 1 ^ (~self->spot & 1)) + 1) * 3;

    Layout *pictures = Pile_Pictures;
    /* the size is stored as width * 1000 + height, 0 means ask the picture */
    int32_t size = FIELD(int32_t, pictures->list.names, number * 8 + 4);
    if (size == 0) {
        void *picture = BanishedPile_Picture(pictures, number, &slot);
        VCALL(picture, SURFACE_GET_SIZE, &width, &height);
        pictures = Pile_Pictures;
        width /= 2;
        height /= 2;
    } else {
        width = size / 1000;
        height = size % 1000;
    }

    uint32_t picture_x = x + (width - middle_x);
    uint32_t picture_y = y + (height - middle_y);
    void *picture = BanishedPile_Picture(pictures, number, &slot);
    return VCALL(picture, SURFACE_GET_PIXEL_OPACITY, picture_x, picture_y) != 0;
}
