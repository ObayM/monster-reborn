#include "../decomp.h"

/* Sizes the picture from the card list while it has no pixels yet, and redraws it when marked dirty */
GAME_FN(0x41ed80, THISCALL, uint32_t, CardPicture_Prepare, (uint32_t *self)) {
    uint8_t *self_bytes = (uint8_t *)self;
    uint32_t card, width, height;
    if (FIELD(uint32_t, self_bytes, 0x74) == 0) {
        uint8_t *list = FIELD(uint8_t *, self_bytes, 0x8c);
        uint32_t *cards;
        uint32_t *vtable;
        uint32_t angle_remainder;
        uint32_t scaled_height;
        card = FIELD(uint32_t, self_bytes, 0x90);
        cards = FIELD(uint32_t *, list, 0x50);
        CALL_THIS(((uint32_t *)*cards)[0], cards, &card);
        CALL_THIS(((uint32_t *)FIELD(uint32_t, list, 0))[2], list, card, 0xffffffff);
        FIELD(uint32_t, FIELD(uint8_t *, list, 0x28), card * 4) = 0;
        {
            uint32_t *entry = FIELD(uint32_t *, FIELD(uint8_t *, list, 0x60), card * 8 + 4);
            CALL_THIS(((uint32_t *)*entry)[0x38 / 4], entry, &width, &height);
        }
        if (FIELD(uint32_t, self_bytes, 0x84) != 0) {
            width = WIN32(MulDiv, width, FIELD(uint32_t, self_bytes, 0x84), 0x10000);
            scaled_height = WIN32(MulDiv, height, FIELD(uint32_t, self_bytes, 0x84), 0x10000);
            height = scaled_height;
        } else {
            scaled_height = height;
        }
        angle_remainder = (uint32_t)((int32_t)FIELD(uint32_t, self_bytes, 0x80) % 0xb4);
        vtable = (uint32_t *)*self;
        if (angle_remainder == 0) {
            CALL_THIS(vtable[0x68 / 4], self, width, scaled_height, 0);
        } else {
            CALL_THIS(vtable[0x68 / 4], self, scaled_height, width, 0);
        }
    }
    if ((uint8_t)FIELD(uint8_t, self_bytes, 0x88) != 0) {
        uint8_t *list = FIELD(uint8_t *, self_bytes, 0x8c);
        uint32_t *cards;
        uint32_t card = FIELD(uint32_t, self_bytes, 0x90);
        FIELD(uint8_t, self_bytes, 0x88) = 0;
        cards = FIELD(uint32_t *, list, 0x50);
        CALL_THIS(((uint32_t *)*cards)[0], cards, &card);
        CALL_THIS(((uint32_t *)FIELD(uint32_t, list, 0))[2], list, card, 0xffffffff);
        FIELD(uint32_t, FIELD(uint8_t *, list, 0x28), card * 4) = 0;
        CALL(Sprite_DrawRotated, self,
                   FIELD(uint32_t, FIELD(uint8_t *, list, 0x60), card * 8 + 4),
                   0, 0, FIELD(uint32_t, self_bytes, 0x80), FIELD(uint32_t, self_bytes, 0x84));
    }
    return (uint32_t)self;
}
