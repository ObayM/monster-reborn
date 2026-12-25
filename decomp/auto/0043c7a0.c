#include "../types/card_view.h"

/* how far outside the card a click still counts, worked out from the pile's count */
static int32_t Pile_ClickMargin(int32_t count)
{
    if (count >= 40) return 10;
    int32_t t = count - 1;
    return (t + ((t >> 31) & 3)) >> 2;
}

/* is (x,y) on the pile's card, with a margin that grows with the count */
GAME_FN(0x43c7a0, THISCALL, uint32_t, Pile_HitTest, (Pile *self, int32_t x, int32_t y)) {
    int32_t count = self->count;
    if (count == 0) return 0;
    int32_t margin = Pile_ClickMargin(count);

    CardSpot spot;
    spot.word = self->spot;
    uint64_t pos = CALL64(Place_GetZonePos, spot.player, spot.place, 0);
    int32_t cx = (int32_t)pos;
    int32_t cy = (int32_t)(pos >> 32);

    int32_t half_w = CardArt_MiniWidth / 2;
    int32_t half_h = CardArt_MiniHeight / 2;

    int32_t right;
    if (cx > 0x190) {
        if (cx - half_w > x) return half_w & ~0xffu;
        right = cx + half_w + margin;
    } else {
        if (cx - half_w - margin > x) return half_w & ~0xffu;
        right = cx + half_w;
    }
    if (x >= right) return right & ~0xffu;
    if (cy - half_h - margin > y) return half_h & ~0xffu;
    int32_t bottom = cy + half_h;
    if (y >= bottom) return bottom & ~0xffu;
    return (bottom & ~0xffu) | 1;
}
