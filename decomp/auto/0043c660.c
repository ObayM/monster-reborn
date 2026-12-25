#include "../types/card_pile.h"

/* removes the pile's top card: the pile takes the facing of the card below, which becomes the new top */
GAME_FN(0x43c660, THISCALL, void, Pile_RemoveCard, (Pile *self)) {
    uint16_t spot = self->spot;
    int32_t top = 0;
    if ((spot & 0x3e) != 0x1a)
        top = (int32_t)CALL(Place_CountCards, spot & 1, (spot >> 1) & 0x1f) - 1;

    spot = self->spot;
    uint32_t face_up = CALL(Card_IsFaceUp, spot & 1, (spot >> 1) & 0x1f, top) != 0;

    spot = self->spot;
    /* the original passes this pointer with only its low byte replaced by the facing flag */
    CALL(Pile_SetPlace, self, spot & 1, (spot >> 1) & 0x1f, ((uint32_t)(uintptr_t)self & 0xffffff00u) | face_up);

    spot = self->spot;
    int32_t count = self->count - 1;
    self->count = count;
    if ((spot & 0x3e) != 0x1a) {
        uint32_t mixed = ((((uint32_t)count + 0x3ffu) << 6) ^ spot) & 0x3fc0u;
        self->spot = (uint16_t)(spot ^ mixed);
    }
}
