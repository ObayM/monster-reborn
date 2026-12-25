#include "../pictures.h"
#include "../types/screen_effect.h"

/* draws the summon effect: the card blended in while it grows, then a scrolling close-up of its mini picture */
GAME_FN(0x44fa10, THISCALL, uint32_t, SummonEffect_Draw, (ScreenEffect *self, uint32_t target)) {
    CardSpot *spot = (CardSpot *)((uint8_t *)self + 0x1c);
    uint32_t time = self->time;
    uint32_t flags = spot->word;
    uint32_t side = (~Duel_Seats & 1) ^ (~flags & 1);
    int32_t angle = ((flags >> 14 & 1) + side * 2) << 7;
    int32_t size = (time + 0x40) << 8;
    int32_t slot;

    if (size <= 0x8000) {
        int32_t alpha = EASE(time + 0x38) >> 8;
        slot = FIELD(int32_t, self, 0x20);
        uint32_t card = picture(CardArt_FullList, &slot);
        return CALL(Sprite_DrawBlendedRotated, target, card, FIELD(uint32_t, self, 0x14), FIELD(uint32_t, self, 0x18),
                    angle, size, size, alpha);
    }

    int32_t alpha = EASE(time - 0xa0) * 3 >> 10;
    if (alpha > 0xff)
        alpha = 0xff;

    Layout *pictures = (Layout *)((uint8_t *)self + 0x28);
    void *picker = pictures->list.ref.obj;
    slot = 0;
    VCALL(picker, 0, &slot);
    VCALL(pictures, 8, slot, -1);
    FIELD(uint32_t *, pictures, 0x28)[slot] = 0;
    uint32_t image = FIELD(uint32_t *, pictures, 0x60)[slot * 2 + 1];
    int32_t width, height;
    VCALL(image, SURFACE_GET_SIZE, &width, &height);

    int32_t top = (int32_t)(self->time * 5u) / 8 % height;
    int32_t part_width = CardArt_MiniWidth;
    int32_t part_height = CardArt_MiniHeight;
    if (FIELD(uint8_t, self, 0x1d) & 0x40) {
        int32_t swap = part_width;
        part_width = part_height;
        part_height = swap;
    }

    /* the part shown wraps around the bottom of the picture */
    int32_t bottom = (top + part_height) % height;
    struct rect part = { 0, top, part_width, bottom };
    if (bottom < top) {
        struct rect wrapped = { 0, 0, part_width, bottom };
        slot = 0;
        image = picture(pictures, &slot);
        int32_t y = FIELD(int32_t, self, 0x18) - part_height / 2 - part.top + height;
        int32_t x = FIELD(int32_t, self, 0x14) - part_width / 2;
        VCALL(target, 0x18, image, x, y, alpha, &wrapped, 0, 0);
        part.bottom = height;
    }

    slot = 0;
    image = picture(pictures, &slot);
    int32_t y = FIELD(int32_t, self, 0x18) - part_height / 2;
    int32_t x = FIELD(int32_t, self, 0x14) - part_width / 2;
    return VCALL(target, 0x18, image, x, y, alpha, &part, 0, 0);
}
