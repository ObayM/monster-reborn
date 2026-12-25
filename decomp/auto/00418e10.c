#include "../types/card_view.h"
#include "../pictures.h"

/* is the point on the card? */
GAME_FN(0x418e10, THISCALL, uint8_t, CardView_Contains, (CardView *self, int x, int y))
{
    int w, h;
    if ((uint8_t)VCALL(self, CARDVIEW_IS_MOVING)) return 0;

    uint32_t pictures = self->face >= 0x80 ? (uint32_t)&self->art : CardView_BackPictures;
    uint32_t picture = CALL_THIS(self->spot.place == 11 ? AT_CardArt_GetHandPicture : AT_CardArt_GetFieldPicture,
                                pictures, self->angle / 128 * 90);
    VCALL(picture, SURFACE_GET_SIZE, &w, &h);
    int cx = self->x, cy = self->y;
    return x >= cx - w / 2 && x < cx + w / 2 && y >= cy - h / 2 && y < cy + h / 2;
}
