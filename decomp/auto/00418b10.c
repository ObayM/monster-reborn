#include "../decomp.h"

/* sets a card id field, notifies the sub-object at +0x54, and caches two 16-bit values for valid ids */
GAME_FN(0x418b10, THISCALL, void, CardView_SetCardId, (uint32_t self, int32_t id)) {
    FIELD(int32_t, self, 0x10) = id;
    CALL(CardArt_SetCard, self + 0x54, id);
    if (id > 0) {
        FIELD(uint32_t, self, 0x4c) = CALL(Card_Attack, id) & 0xffff;
        FIELD(uint32_t, self, 0x50) = CALL(Card_Defense, id) & 0xffff;
    }
}
