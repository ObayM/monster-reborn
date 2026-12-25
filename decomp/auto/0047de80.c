#include "../types/card_album.h"
#include "../types/pointer_glide.h"

/* works out which button or card on the page the pointer is over, into self->pointed;
 * after it rests on a card for a moment, that card is shown in the detail panel */
GAME_FN(0x47de80, THISCALL, uint32_t, CardAlbum_UpdatePointed, (CardAlbum *self)) {
    PointerGlide *pointer = GAME_VAR(PointerGlide *, ADDR(Pointer_Object));
    uint8_t *fr = (uint8_t *)guest_frame();
    int32_t *px = (int32_t *)(fr + 0x10);
    int32_t *py = (int32_t *)(fr + 0x14);
    uint32_t hit;

    if (pointer->moving == 0) {
        uint8_t *mouse_source = (uint8_t *)(self->game + 0x248);
        VCALL(mouse_source, 4, px, py);
    } else {
        *px = pointer->from_x + pointer->dx;
        *py = pointer->from_y + pointer->dy;
    }

    int32_t x = *px;
    int32_t y = *py;

    if (x == self->last_mouse_x && y == self->last_mouse_y) {
        int32_t frames = self->still_frames;
        self->still_frames = frames + 1;
        if (frames == 3) {
            int32_t grid_place = self->pointed;
            if (grid_place >= 0 && grid_place < 50) {
                int32_t card_index = grid_place + self->page * 50;
                if (card_index >= 0 && card_index < self->count) {
                    uint32_t card = self->cards[card_index];
                    if (GAME_VAR(uint8_t, ADDR(Trunk_Cards) + card * 2) == 0) card = 0;
                    VCALL(&self->card_info, CARDINFO_SET_CARD, card);
                    x = *px;
                    y = *py;
                }
            }
        }
    } else {
        self->still_frames = 0;
    }

    self->last_mouse_x = x;
    self->last_mouse_y = y;
    self->pointed = (int32_t)0xfffffff7;

    if (self->has_older) {
        hit = CALL(CardAlbum_IsInButton, self, x, y, 0xd);
        if ((uint8_t)hit) {
            self->pointed = ALBUM_NEWEST;
            return hit;
        }
        hit = CALL(CardAlbum_IsInButton, self, x, y, 0x10);
        if ((uint8_t)hit) {
            self->pointed = ALBUM_ALL;
            return hit;
        }
    }

    hit = CALL(CardAlbum_IsInButton, self, x, y, 1);
    if ((uint8_t)hit) {
        self->pointed = ALBUM_BACK;
        return hit;
    }
    hit = CALL(CardAlbum_IsInButton, self, x, y, 1);
    if ((uint8_t)hit) {
        self->pointed = ALBUM_BACK;
        return hit;
    }
    hit = CALL(CardAlbum_IsInButton, self, x, y, 5);
    if ((uint8_t)hit) {
        self->pointed = ALBUM_PREVIOUS;
        return hit;
    }
    hit = CALL(CardAlbum_IsInButton, self, x, y, 7);
    if ((uint8_t)hit) {
        self->pointed = ALBUM_NEXT;
        return hit;
    }

    x = *px;
    y = *py;

    /* a 10 by 5 grid of card thumbnails, 55 x 87 pixels to a cell */
    int32_t dx = x - self->grid_x;
    int32_t dy = y - self->grid_y;
    if (dx < 0 || dy < 0) return hit;

    int32_t column = dx / 55;
    int32_t row = dy / 87;
    if (column < 0 || column >= 10 || row < 0 || row >= 5) return 0;
    if (dx % 55 >= CardArt_MiniWidth) return (uint32_t)column;
    if (dy % 87 >= CardArt_MiniHeight) return (uint32_t)row;

    hit = (uint32_t)(column + row * 10);
    self->pointed = (int32_t)hit;
    return hit;
}
