#include "../types/deck_table.h"

/* adds a value to one of the stat counters chosen by kind and updates the matching label's picture */
GAME_FN(0x464580, THISCALL, void, DeckTable_CountCard, (DeckTable *self, uint32_t card, int32_t kind, int32_t amount)) {
    int32_t count;
    if (kind == 0) {
        uint32_t frame = CALL(Card_Frame, card) & 0xffff;
        switch (frame) {
        case 0: self->totals[0] += amount; break;   /* normal */
        case 1: self->totals[1] += amount; break;   /* effect */
        case 2: self->totals[7] += amount; break;   /* fusion */
        case 3: self->totals[4] += amount; break;   /* ritual */
        case 7: self->totals[2] += amount; break;   /* spell */
        case 8: self->totals[3] += amount; break;   /* trap */
        }
        count = self->totals[5] + amount;
        self->totals[5] = count;
        if (count >= 40 && count <= 80) {
            CALL(Label_SetPicture, &self->counts[5], 0, 9);
        } else {
            CALL(Label_SetPicture, &self->counts[5], 1, 9);
        }
    } else if (kind == 1) {
        count = self->totals[6] + amount;
        self->totals[6] = count;
        CALL(Label_SetPicture, &self->counts[6], count > 15 ? 1 : 0, 9);
    } else if (kind == 2) {
        count = self->totals[7] + amount;
        self->totals[7] = count;
        CALL(Label_SetPicture, &self->counts[7], count > 15 ? 1 : 0, 9);
    }
}
