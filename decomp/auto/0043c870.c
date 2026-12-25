#include "../types/card_pile.h"

/* steps the pile's animation and records its count as the thickness number of its zone */
GAME_FN(0x43c870, THISCALL, void, Pile_Update, (Pile *self)) {
    CALL(CardView_Update, self);

    int32_t thickness = self->count;
    if (thickness < 40) {
        int32_t x = thickness - 1;
        thickness = (x + ((x >> 31) & 3)) >> 2;
    } else {
        thickness = 10;
    }

    uint32_t spot = self->spot;
    uint32_t place = (spot >> 1) & 0x1f;
    uint32_t player = spot & 1;
    if (place == 0xc) {
        GAME_VAR(int32_t, ADDR(Pile_FusionThickness) + player * 4) = thickness;
    } else if (place == 0xd) {
        GAME_VAR(int32_t, ADDR(Pile_DeckThickness) + player * 4) = thickness;
    } else if (place == 0xe) {
        GAME_VAR(int32_t, ADDR(Pile_GraveThickness) + player * 4) = thickness;
    }

    switch (self->mode) {
    case PILE_SHUFFLE:
        self->timer -= 8;
        if (self->timer <= 0) {
            self->mode = PILE_STILL;
            self->timer = 0;
            return;
        }
        break;
    case PILE_NEW_TOP:
        self->layer = 0x110;
        self->timer += 0x20;
        if (self->timer < 0x100) break;
        uint32_t new_card = self->new_top;
        self->mode = PILE_STILL;
        self->timer = 0;
        VCALL(self, PILE_SET_CARD, new_card);
        self->layer = 0x100;
        return;
    case PILE_FLIP:
        self->timer += 0x20;
        if (self->timer < 0x100) break;
        self->mode = PILE_STILL;
        self->timer = 0;
        return;
    case PILE_FLASH:
        self->timer -= 1;
        if (self->timer <= 0) {
            self->mode = PILE_STILL;
            self->timer = 0;
        }
        break;
    }
}
