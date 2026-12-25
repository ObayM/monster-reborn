#include "../types/card_tile.h"
#include "../types/image_list.h"
#include "../pictures.h"

/* whether (x, y) is on the card, centred on its position. In the trunk only the left and upper 7/10 count */
GAME_FN(0x46aef0, THISCALL, uint8_t, CardTile_HitTest, (CardTile *self, int32_t x, int32_t y)) {
    int32_t width, height;
    int index;

    if ((uint8_t)VCALL(self, TILE_IS_MOVING)) return 0;

    Layout *cards = CardArt_MiniList;
    uint32_t mini;
    if (self->turn > 0x7f) {
        index = self->sprite.card;
        mini = picture(cards, &index);
    } else {
        index = 0;
        mini = picture(cards, &index);
    }
    PICTURE_SIZE(mini, &width, &height);

    int32_t centre_x = self->x;
    int32_t centre_y = self->y;

    if (self->row == 3) {
        if (x < centre_x - width / 2) return 0;
        if (x >= width * 7 / 10 - width / 2 + centre_x) return 0;
        if (y < centre_y - height / 2) return 0;
        if (y >= height * 7 / 10 - height / 2 + centre_y) return 0;
        return 1;
    }
    if (x < centre_x - width / 2) return 0;
    if (x >= centre_x + width / 2) return 0;
    if (y < centre_y - height / 2) return 0;
    if (y >= centre_y + height / 2) return 0;
    return 1;
}
