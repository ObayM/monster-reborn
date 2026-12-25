#include "../types/card_album.h"

/* The scroll bar's value, but only once it is shown (0x3c and 0x54 are the ScrollBar fields before its Layout) */
GAME_FN(0x47d570, THISCALL, uint32_t, AlbumScrollBar_GetValue, (AlbumScrollBar *self))
{
    if (FIELD(uint8_t, self, 0x3c) == 0) {
        return 0;
    }
    return FIELD(uint32_t, self, 0x54);
}
