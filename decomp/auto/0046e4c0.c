#include "../types/card_tile.h"
#include "../types/game.h"

/* returns [g+0x50] when one of four slots is non-empty and its id differs from this+0xb4, else -1 */
GAME_FN(0x46e4c0, THISCALL, uint32_t, DeckEdit_GetIdleFilm, (uint8_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    Game *game = *(Game **)(self + 0xc);
    VCALL(&game->mouse, 4, frame + 0x10, frame + 0x0c);
    CardTile *pointed = DeckTable_PointedTile;
    uint8_t *slot = self + 0x5390;
    for (int i = 0; i < 4; i++, slot += 0x10) {
        uint32_t first = FIELD(uint32_t, slot, 0);
        if (first == 0) continue;
        if (((FIELD(uint32_t, slot, 4) - first) & 0xfffffff0) == 0) continue;
        if (pointed == 0) continue;
        if (FIELD(uint32_t, self, 0xb4) != pointed->card)
            return pointed->card;
    }
    return 0xffffffff;
}
