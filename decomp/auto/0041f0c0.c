#include "../decomp.h"

/* sets the current id on an object, releasing the old resource and notifying five sub-objects */
GAME_FN(0x41f0c0, THISCALL, void, CardArt_SetCard, (uint32_t self, int32_t value)) {
    int32_t cur = FIELD(int32_t, self, 4);
    if (cur != value) {
        if (cur >= 0) {
            uint32_t a = (uint32_t)CardArt_FullList;
            CALL_THIS(((uint32_t *)FIELD(uint32_t, a, 0))[3], a, cur);
            uint32_t b = (uint32_t)CardArt_MiniList;
            CALL_THIS(((uint32_t *)FIELD(uint32_t, b, 0))[3], b, FIELD(int32_t, self, 4));
        }
        uint32_t vt = FIELD(uint32_t, self, 8);
        FIELD(int32_t, self, 4) = value;
        CALL_THIS(((uint32_t *)vt)[1], self + 8);
        CALL_THIS(((uint32_t *)FIELD(uint32_t, self, 0x18))[1], self + 0x18);
        CALL_THIS(((uint32_t *)FIELD(uint32_t, self, 0x28))[1], self + 0x28);
        CALL_THIS(((uint32_t *)FIELD(uint32_t, self, 0x38))[1], self + 0x38);
        CALL_THIS(((uint32_t *)FIELD(uint32_t, self, 0x48))[1], self + 0x48);
    }
}
