#include "../types/card_album.h"
#include "../types/keys.h"

/* moves the album's selection with the arrow keys */
GAME_FN(0x47e280, THISCALL, void, CardAlbum_HandleKeys, (CardAlbum *self)) {
#define PRESSED(action) ((uint8_t)CALL(Keys_IsPressed, Keys_Object, (action)))
#define POINT_AT(index) CALL(CardAlbum_PointAt, self, (uint32_t)(index))
    int32_t sel = self->pointed;
    if (sel == ALBUM_NEWEST) {
        if (PRESSED(KEY_LEFT)) POINT_AT(ALBUM_NEXT);
        if (PRESSED(KEY_UP)) POINT_AT(49);
        return;
    }
    if (sel == ALBUM_ALL) {
        if (PRESSED(KEY_RIGHT)) POINT_AT(ALBUM_PREVIOUS);
        if (PRESSED(KEY_UP)) POINT_AT(40);
        return;
    }
    if (sel < 0) {
        if (PRESSED(KEY_RIGHT)) POINT_AT(ALBUM_BACK);
        if (PRESSED(KEY_UP)) POINT_AT(ALBUM_BACK);
        if (PRESSED(KEY_DOWN)) POINT_AT(9);
        return;
    }
    if (sel < ALBUM_PREVIOUS) {
        if (PRESSED(KEY_LEFT)) sel--;
        if (PRESSED(KEY_RIGHT)) sel++;
        if (PRESSED(KEY_UP)) sel -= 10;
        if (PRESSED(KEY_DOWN)) sel += 10;
        if (sel < 0)
            sel = ALBUM_BACK;
        else if (sel >= ALBUM_PREVIOUS)
            sel = (sel % 10 >= 5) + ALBUM_PREVIOUS;
        if (sel == self->pointed) return;
        POINT_AT(sel);
        return;
    }
    if (sel == ALBUM_NEXT) {
        if (PRESSED(KEY_LEFT)) POINT_AT(ALBUM_PREVIOUS);
        if (PRESSED(KEY_RIGHT)) POINT_AT(ALBUM_NEWEST);
    } else {
        if (PRESSED(KEY_LEFT)) POINT_AT(ALBUM_ALL);
        if (PRESSED(KEY_RIGHT)) POINT_AT(ALBUM_NEXT);
    }
    if (PRESSED(KEY_UP)) {
        int32_t cur = self->pointed;
        POINT_AT(ALBUM_PREVIOUS - (cur != ALBUM_PREVIOUS ? 1 : 10));
    }
#undef PRESSED
#undef POINT_AT
}
