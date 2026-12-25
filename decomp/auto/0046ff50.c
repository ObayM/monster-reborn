#include "../decomp.h"

/* looks up the entry for an index, clears it, and stores the result into fields 0x90/0x94/0x98 of this */
GAME_FN(0x46ff50, THISCALL, uint32_t, Label_SetPicture, (uint8_t *self, int32_t idx, int32_t flag)) {
    uint8_t *g = GAME_VAR(uint8_t *, ADDR(Label_Pictures));
    int32_t slot = idx;
    int32_t l1, l2;
    uint8_t *o;

    o = FIELD(uint8_t *, g, 0x50);
    CALL_THIS(FIELD(uint32_t *, o, 0)[0], o, &slot);
    CALL_THIS(FIELD(uint32_t *, g, 0)[2], g, slot, 0xffffffff);
    FIELD(uint32_t, FIELD(uint8_t *, g, 0x28), slot * 4) = 0;
    o = FIELD(uint8_t *, FIELD(uint8_t *, g, 0x60), slot * 8 + 4);
    CALL_THIS(FIELD(uint32_t *, o, 0)[0x38 / 4], o, &l2, &l1);

    if (flag != 0) {
        FIELD(int32_t, self, 0x90) = flag;
        FIELD(int32_t, self, 0x94) = l1;
        FIELD(int32_t, self, 0x98) = idx;
        return (uint32_t)l1;
    }
    FIELD(int32_t, self, 0x98) = idx;
    FIELD(int32_t, self, 0x90) = l2 / 11;
    FIELD(int32_t, self, 0x94) = l1;
    return (uint32_t)l2 * 0x2e8ba2e9u;
}
