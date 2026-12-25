#include "../decomp.h"

/* adds a value to one of the stat counters selected by param_3 and updates a flag on a sub-object */
GAME_FN(0x464580, THISCALL, void, DeckTable_CountCard, (uint8_t *self, uint32_t a, int32_t kind, int32_t amount)) {
    int32_t v;
    if (kind == 0) {
        uint32_t t = CALL(Card_Frame, a) & 0xffff;
        switch (t) {
        case 0: FIELD(int32_t, self, 0x8cc) += amount; break;
        case 1: FIELD(int32_t, self, 0x8d0) += amount; break;
        case 2: FIELD(int32_t, self, 0x8e8) += amount; break;
        case 3: FIELD(int32_t, self, 0x8dc) += amount; break;
        case 7: FIELD(int32_t, self, 0x8d4) += amount; break;
        case 8: FIELD(int32_t, self, 0x8d8) += amount; break;
        default: break;
        }
        v = FIELD(int32_t, self, 0x8e0) + amount;
        FIELD(int32_t, self, 0x8e0) = v;
        if (v >= 0x28 && v <= 0x50) {
            CALL(Label_SetPicture, self + 0x644, 0, 9);
        } else {
            CALL(Label_SetPicture, self + 0x644, 1, 9);
        }
    } else if (kind == 1) {
        v = FIELD(int32_t, self, 0x8e4) + amount;
        FIELD(int32_t, self, 0x8e4) = v;
        CALL(Label_SetPicture, self + 0x71c, v > 0xf ? 1 : 0, 9);
    } else if (kind == 2) {
        v = FIELD(int32_t, self, 0x8e8) + amount;
        FIELD(int32_t, self, 0x8e8) = v;
        CALL(Label_SetPicture, self + 0x7f4, v > 0xf ? 1 : 0, 9);
    }
}
