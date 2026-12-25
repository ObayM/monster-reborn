#include "../types/card_album.h"

/* moves the pointer to a grid card, or to a button for the special indices */
GAME_FN(0x47e1a0, THISCALL, void, CardAlbum_PointAt, (CardAlbum *self, int32_t idx)) {
    if (self->has_older && idx == ALBUM_NEWEST) {
        CALL(CardAlbum_PointAtButton, self, 13);
        return;
    }
    if (self->has_older && idx == ALBUM_ALL) {
        CALL(CardAlbum_PointAtButton, self, 16);
        return;
    }
    if (idx < 0) {
        CALL(CardAlbum_PointAtButton, self, 1);
        return;
    }
    if (idx < ALBUM_PREVIOUS) {
        int32_t x = (idx % 10) * 55 + self->grid_x + CardArt_MiniWidth / 2;
        int32_t y = (idx / 10) * 87 + self->grid_y + CardArt_MiniHeight / 2;
        CALL_THIS(AT_PointerGlide_StartIfKeysUsed, Pointer_Object, x, y);
        return;
    }
    if (idx == ALBUM_PREVIOUS) {
        CALL(CardAlbum_PointAtButton, self, 5);
        return;
    }
    if (idx == ALBUM_NEXT)
        CALL(CardAlbum_PointAtButton, self, 7);
}
