#include "../decomp.h"

/* asks the list's picker which row *slot is, selects it, clears its mark and returns its sprite */
static uint32_t PickSprite_44fa10(uint32_t list, int32_t *slot)
{
    uint32_t picker = FIELD(uint32_t, list, 0x50);

    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, picker, 0), 0), picker, slot);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, list, 0), 8), list, *slot, 0xffffffffu);
    FIELD(uint32_t, FIELD(uint32_t, list, 0x28), *slot * 4) = 0;
    return FIELD(uint32_t, FIELD(uint32_t, list, 0x60), *slot * 8 + 4);
}

GAME_FN(0x44fa10, THISCALL, uint32_t, SummonEffect_Draw, (uint32_t self, uint32_t target)) {
    uint32_t a = FIELD(uint32_t, self, 0x10);
    uint32_t flags = FIELD(uint16_t, self, 0x1c);
    uint32_t side = (~(uint32_t)Duel_Seats & 1u) ^ (~flags & 1u);
    int32_t angle = (((flags >> 14) & 1u) + side * 2u) << 7;
    int32_t size = (a + 0x40u) << 8;
    int32_t slot;

    if (size <= 0x8000) {
        int32_t scale = GAME_VAR(int32_t, ADDR(Math_Cosines) + ((a + 0x38u) & 0x1ffu) * 4u) >> 8;
        slot = FIELD(int32_t, self, 0x20);
        uint32_t sprite = PickSprite_44fa10((uint32_t)CardArt_FullList, &slot);

        return CALL(Sprite_DrawBlendedRotated, target, sprite, FIELD(uint32_t, self, 0x14),
                          FIELD(uint32_t, self, 0x18), angle, size, size, scale);
    }

    angle = (int32_t)(GAME_VAR(uint32_t, ADDR(Math_Cosines) + ((a - 0xa0u) & 0x1ffu) * 4u) * 3u) >> 10;
    if (angle > 0xff) {
        angle = 0xff;
    }

    uint32_t list = self + 0x28u;
    uint32_t picker = FIELD(uint32_t, self, 0x78);
    slot = 0;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, picker, 0), 0), picker, &slot);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, list, 0), 8), list, slot, 0xffffffffu);
    FIELD(uint32_t, FIELD(uint32_t, list, 0x28), slot * 4) = 0;

    uint32_t sprite = FIELD(uint32_t, FIELD(uint32_t, list, 0x60), slot * 8 + 4);
    int32_t width, height;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, sprite, 0), 0x38), sprite, &width, &height);

    int32_t divisor = height;
    int32_t top = (int32_t)(FIELD(uint32_t, self, 0x10) * 5u) / 8 % divisor;
    int32_t half_x = CardArt_MiniWidth;
    int32_t half_y = CardArt_MiniHeight;
    if (FIELD(uint8_t, self, 0x1d) & 0x40u) {
        int32_t t = half_x;
        half_x = half_y;
        half_y = t;
    }

    int32_t bottom = (top + half_y) % divisor;
    int32_t rect[4] = { 0, top, half_x, bottom };

    if (bottom < top) {
        int32_t wrap[4] = { 0, 0, half_x, bottom };
        slot = 0;
        sprite = PickSprite_44fa10(list, &slot);
        uint32_t vt = FIELD(uint32_t, target, 0);
        uint32_t y = FIELD(uint32_t, self, 0x18) - half_y / 2 - rect[1] + height;
        uint32_t x = FIELD(uint32_t, self, 0x14) - half_x / 2;
        CALL_THIS(FIELD(uint32_t, vt, 0x18), target, sprite, x, y, angle, wrap, 0u, 0u);
        rect[3] = height;
    }

    slot = 0;
    sprite = PickSprite_44fa10(list, &slot);
    uint32_t vt = FIELD(uint32_t, target, 0);
    uint32_t y = FIELD(uint32_t, self, 0x18) - half_y / 2;
    uint32_t x = FIELD(uint32_t, self, 0x14) - half_x / 2;
    return CALL_THIS(FIELD(uint32_t, vt, 0x18), target, sprite, x, y, angle, rect, 0u, 0u);
}
