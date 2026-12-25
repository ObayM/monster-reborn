#include "../types/card_album.h"

/* opens the album one frame's worth: sets the opening animation going, points at the next page arrow and draws everything once */
GAME_FN(0x47f5c0, THISCALL, uint32_t, CardAlbum_FirstFrame, (CardAlbum *self, uint32_t arg)) {
    self->opening = 0x100;
    CALL(CardAlbum_PointAt, self, ALBUM_NEXT);
    CALL(ScreenObject_UpdateAll, 1);
    CALL(ScreenObject_DrawAll, arg, 1);
    CALL(CardAlbum_DrawPageArrows, self, arg);
    CALL(CardAlbum_DrawDecorations, self, arg);
    CALL(CardAlbum_DrawCards, self, arg);
    return CALL(CardAlbum_DrawCounter, self, arg);
}
