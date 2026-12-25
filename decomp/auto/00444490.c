#include "../pictures.h"
#include "../types/std.h"

/* Animates the last result while its fade timer runs; the picture depends on how the last duel ended. */
GAME_FN(0x444490, THISCALL, uint32_t, Match_DrawLastResult, (uint8_t *self, void *arg)) {
    if (FIELD(uint8_t, self, 0x14) != 0) {
        FIELD(uint32_t, self, 0x10) += 0x10;
    }

    int32_t picture = (int32_t)GAME_VAR(uint8_t, 0x5f3257 + (uint32_t)Match_DuelCount) - 1;
    uint32_t lost = CALL(Net_IsLost);
    if (lost != 0) {
        picture = 3;
    }

    uint32_t fade = 0x100 - FIELD(uint32_t, self, 0x10);
    if ((int32_t)fade <= 0 || picture < 0) {
        FIELD(uint8_t, self, 0x4) = 0;
        return lost;
    }

    uint32_t slot = (uint32_t)picture;
    VCALL((void *)FIELD(uint32_t, self, 0x68), 0, &slot);
    VCALL(self + 0x18, 8, slot, 0xffffffff);
    ((uint32_t *)FIELD(uint32_t, self, 0x40))[slot] = 0;
    uint32_t entry = *(uint32_t *)(FIELD(uint32_t, self, 0x78) + slot * 8 + 4);
    return VCALL(arg, 0x50, entry, 0x190, 0x12c, 0, fade);
}
