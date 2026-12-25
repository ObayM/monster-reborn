#include "../decomp.h"

/* initializes this (forwarding two args), allocates a 0xac-byte child record and links it up */
GAME_FN(0x43d440, THISCALL, uint32_t, BanishedPile_PushCard, (uint8_t *self, uint32_t p1, uint32_t p2)) {
    CALL(Pile_AddCard, self, p1, p2);
    uint32_t alloc = CALL(Mem_Alloc, 0xac);
    *(uint32_t *)((uint8_t *)guest_frame() + 0x1c) = alloc;
    uint32_t res = 0;
    if (alloc != 0) {
        uint16_t *out = (uint16_t *)((uint8_t *)guest_frame() + 0x20);
        uint32_t field = CALL(CardView_GetSpot, self, out);
        res = CALL(BanishEffect_Construct, alloc, p1, field);
    }
    uint32_t ret = CALL(DuelField_AddOverlay, res);
    FIELD(uint32_t, self, 0x18) = 1;
    FIELD(uint32_t, self, 0x1c) = 0x100;
    return ret;
}
