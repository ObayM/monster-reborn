#include "../types/surface.h"

/* asks the list's picker which row *slot is, selects it, clears its mark and returns its sprite */
static uint32_t PickSprite_44fa10(uint32_t list, int32_t *slot)
{
    uint32_t picker = FIELD(uint32_t, list, 0x50);

    VCALL(picker, 0, slot);
    VCALL(list, 8, *slot, 0xffffffffu);
    FIELD(uint32_t, FIELD(uint32_t, list, 0x28), *slot * 4) = 0;
    return FIELD(uint32_t, FIELD(uint32_t, list, 0x60), *slot * 8 + 4);
}

/* draws the summon effect: the card blended in while it grows, then a scrolling close-up of its mini picture */
GAME_FN(0x44fa10, THISCALL, uint32_t, SummonEffect_Draw, (uint32_t self, uint32_t target)) {
    uint32_t progress = FIELD(uint32_t, self, 0x10);
    uint32_t flags = FIELD(uint16_t, self, 0x1c);
    uint32_t side = (~(uint32_t)Duel_Seats & 1u) ^ (~flags & 1u);
    int32_t angle = (((flags >> 14) & 1u) + side * 2u) << 7;
    int32_t size = (progress + 0x40u) << 8;
    int32_t slot;

    if (size <= 0x8000) {
        int32_t scale = GAME_VAR(int32_t, ADDR(Math_Cosines) + ((progress + 0x38u) & 0x1ffu) * 4u) >> 8;
        slot = FIELD(int32_t, self, 0x20);
        uint32_t sprite = PickSprite_44fa10((uint32_t)CardArt_FullList, &slot);

        return CALL(Sprite_DrawBlendedRotated, target, sprite, FIELD(uint32_t, self, 0x14),
                          FIELD(uint32_t, self, 0x18), angle, size, size, scale);
    }

    angle = (int32_t)(GAME_VAR(uint32_t, ADDR(Math_Cosines) + ((progress - 0xa0u) & 0x1ffu) * 4u) * 3u) >> 10;
    if (angle > 0xff) {
        angle = 0xff;
    }

    uint32_t list = self + 0x28u;
    uint32_t picker = FIELD(uint32_t, self, 0x78);
    slot = 0;
    VCALL(picker, 0, &slot);
    VCALL(list, 8, slot, 0xffffffffu);
    FIELD(uint32_t, FIELD(uint32_t, list, 0x28), slot * 4) = 0;

    uint32_t sprite = FIELD(uint32_t, FIELD(uint32_t, list, 0x60), slot * 8 + 4);
    int32_t width, height;
    VCALL(sprite, SURFACE_GET_SIZE, &width, &height);

    int32_t top = (int32_t)(FIELD(uint32_t, self, 0x10) * 5u) / 8 % height;
    int32_t half_x = CardArt_MiniWidth;
    int32_t half_y = CardArt_MiniHeight;
    if (FIELD(uint8_t, self, 0x1d) & 0x40u) {
        int32_t swap = half_x;
        half_x = half_y;
        half_y = swap;
    }

    int32_t bottom = (top + half_y) % height;
    int32_t rect[4] = { 0, top, half_x, bottom };

    if (bottom < top) {
        int32_t wrap[4] = { 0, 0, half_x, bottom };
        slot = 0;
        sprite = PickSprite_44fa10(list, &slot);
        uint32_t y = FIELD(uint32_t, self, 0x18) - half_y / 2 - rect[1] + height;
        uint32_t x = FIELD(uint32_t, self, 0x14) - half_x / 2;
        VCALL(target, 0x18, sprite, x, y, angle, wrap, 0u, 0u);
        rect[3] = height;
    }

    slot = 0;
    sprite = PickSprite_44fa10(list, &slot);
    uint32_t y = FIELD(uint32_t, self, 0x18) - half_y / 2;
    uint32_t x = FIELD(uint32_t, self, 0x14) - half_x / 2;
    return VCALL(target, 0x18, sprite, x, y, angle, rect, 0u, 0u);
}
