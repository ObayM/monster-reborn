#include "../types/janken.h"

/* draws the two body sprites for a seat, then a conditional overlay via the layout's shared object */
GAME_FN(0x45ffa0, THISCALL, void, Janken_DrawTurnFrame,
    (Janken *self, uint32_t *dev, uint32_t seat, int32_t x, int32_t y, int32_t alpha)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *list = (uint32_t *)&self->pictures;
    void *resolver;
    uint32_t overlay_key;
    uint32_t reel;
    uint32_t top;
    uint32_t index;
    uint32_t surface;

    /* 0xffffffff while no hand was chosen */
    if (self->turn_choice < 0) {
        overlay_key = 0xffffffff;
    } else {
        overlay_key = (uint32_t)self->turn_choice ^ Duel_SetupSeat;
    }
    FIELD(uint32_t, frame, 0x10) = overlay_key;

    if (!(self->state == 5 && self->timer < 0x80)) {
        reel = (uint32_t)(((y + 600) / 2) % 6);
        FIELD(uint32_t, frame, 0x14) = reel;

        if (seat != 0) top = self->lower_top;
        else top = self->upper_top;
        FIELD(uint32_t, frame, 0x1c) = top;

        index = reel + 0x21;
        FIELD(uint32_t, frame, 0x20) = index;
        resolver = FIELD(void *, self, 0x60);
        CALL_THIS(*(uint32_t *)*(uint32_t *)resolver, resolver, (uint32_t)(frame + 0x20));

        index = FIELD(uint32_t, frame, 0x20);
        CALL_THIS(((uint32_t *)*list)[2], list, index, 0xffffffff);

        index = FIELD(uint32_t, frame, 0x20);
        FIELD(uint32_t, FIELD(uint8_t *, self, 0x38), index * 4) = 0;
        top = FIELD(uint32_t, frame, 0x1c);
        surface = FIELD(uint32_t, FIELD(uint8_t *, self, 0x70), index * 8 + 4);
        CALL(Sprite_DrawRotated, (uint32_t)dev, surface, (uint32_t)x, top, 0x5a, 0x10000);

        if (seat != 0) top = self->lower_top;
        else top = self->upper_top;
        FIELD(uint32_t, frame, 0x1c) = top;

        reel = FIELD(uint32_t, frame, 0x14);
        index = 0x26 - reel;
        FIELD(uint32_t, frame, 0x20) = index;
        resolver = FIELD(void *, self, 0x60);
        CALL_THIS(*(uint32_t *)*(uint32_t *)resolver, resolver, (uint32_t)(frame + 0x20));

        index = FIELD(uint32_t, frame, 0x20);
        CALL_THIS(((uint32_t *)*list)[2], list, index, 0xffffffff);

        index = FIELD(uint32_t, frame, 0x20);
        FIELD(uint32_t, FIELD(uint8_t *, self, 0x38), index * 4) = 0;
        top = FIELD(uint32_t, frame, 0x1c);
        surface = FIELD(uint32_t, FIELD(uint8_t *, self, 0x70), index * 8 + 4);
        CALL(Sprite_DrawRotated, (uint32_t)dev, surface, (uint32_t)(x + 0x15e), top, 0x5a, 0x10000);
    }

    /* one of four overlays, lit when this seat holds the chosen hand */
    if (alpha >= 0x100) {
        uint32_t chosen = FIELD(uint32_t, frame, 0x10);
        index = (uint32_t)(chosen == seat) + (seat != 0 ? 2u : 0u) + 0x1d;
        FIELD(uint32_t, frame, 0x2c) = index;

        resolver = FIELD(void *, self, 0x60);
        CALL_THIS(*(uint32_t *)*(uint32_t *)resolver, resolver, (uint32_t)(frame + 0x2c));

        index = FIELD(uint32_t, frame, 0x2c);
        CALL_THIS(((uint32_t *)*list)[2], list, index, 0xffffffff);

        index = FIELD(uint32_t, frame, 0x2c);
        FIELD(uint32_t, FIELD(uint8_t *, self, 0x38), index * 4) = 0;
        surface = FIELD(uint32_t, FIELD(uint8_t *, self, 0x70), index * 8 + 4);
        CALL_THIS(((uint32_t *)*dev)[3], dev, surface, (uint32_t)(x + 0x32), (uint32_t)y, 0, 0, 0);
        return;
    }

    if (alpha >= 0) {
        uint32_t chosen = FIELD(uint32_t, frame, 0x10);
        index = (uint32_t)(chosen == seat) + (seat != 0 ? 2u : 0u) + 0x1d;
        FIELD(uint32_t, frame, 0x20) = index;

        resolver = FIELD(void *, self, 0x60);
        CALL_THIS(*(uint32_t *)*(uint32_t *)resolver, resolver, (uint32_t)(frame + 0x20));

        index = FIELD(uint32_t, frame, 0x20);
        CALL_THIS(((uint32_t *)*list)[2], list, index, 0xffffffff);

        index = FIELD(uint32_t, frame, 0x20);
        FIELD(uint32_t, FIELD(uint8_t *, self, 0x38), index * 4) = 0;
        surface = FIELD(uint32_t, FIELD(uint8_t *, self, 0x70), index * 8 + 4);
        CALL_THIS(((uint32_t *)*dev)[6], dev, surface, (uint32_t)(x + 0x32), (uint32_t)y, (uint32_t)alpha, 0, 0, 0);
    }
}
