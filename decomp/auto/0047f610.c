#include "../types/card_album.h"

/* remembers the previous page and starts a slide of 0x100 or -0x100 towards the new one */
GAME_FN(0x47f610, THISCALL, void, CardAlbum_SetPage, (CardAlbum *self, uint32_t page, uint32_t flag)) {
    self->previous_page = self->page;
    self->page = page;
    self->slide = (uint8_t)flag != 0 ? 0x100 : -0x100;
}
