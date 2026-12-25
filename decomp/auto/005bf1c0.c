#include "../types/duel.h"

/* half a card's size in each direction, mirrored for the player on this screen */
GAME_FN(0x5bf1c0, STDCALL, int *, Cursor_GetHandOffset, (int *out, uint32_t player)) {
    int width = CardArt_FullWidth;
    int height = CardArt_FullHeight;
    int direction = 1;
    int inset = -1;
    if (player == SEATS.viewer) {
        direction = -1;
        inset = 0;
    }
    out[0] = (width / 2 / 2 + inset) * direction;
    out[1] = (height / 2 / 2 + inset) * direction;
    return out;
}
