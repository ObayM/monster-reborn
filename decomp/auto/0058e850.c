#include "../decomp.h"

/* Updates player state and builds a duel bitmask from candidate card slots */
GAME_FN(0x58e850, CDECLCALL, uint32_t, sub_58e850, (uint8_t *self)) {
    uint32_t r = CALL(Player_ChangeFlag, (uint32_t)FIELD(uint8_t, self, 2) & 1u, 0x12, 1);
    if ((FIELD(uint8_t, self, 4) & 4u) != 0)
        return r & 0xffff0000u;

    uint32_t uStack_8 = 0;
    if ((int32_t)CALL(Effect_TargetIsThere, (uint32_t)self, 0, (uint32_t)&uStack_8) == 0)
        return 0;

    uint32_t uVar5 = uStack_8 & 0xffu;
    uint32_t byte1 = (uStack_8 >> 8) & 0xffu;

    if (CALL(Target_Makiu, (uint32_t)self, uStack_8) == 0)
        return 0;

    uint32_t slotB = CALL(Monster_Attack, uVar5, byte1);

    uint32_t a = (0xffffffffu - uVar5) & 1u;
    uint8_t *p = (uint8_t *)Place_Flags + a * 0xd44u;

    uint32_t mask = 0;
    for (int32_t i = 0; i < 5; i++) {
        if ((FIELD(uint32_t, p, -6) & 0xfffu) != 0 && (FIELD(uint8_t, p, 0) & 2u) != 0) {
            uint32_t cv = CALL(Monster_Defense, 1u - uVar5, (uint32_t)i);
            if ((int32_t)cv <= (int32_t)slotB) {
                uint32_t sh = ((uint32_t)i - (uVar5 << 4) + 0x10u) & 31u;
                mask |= 1u << sh;
            }
        }
        p += 0x90;
    }

    uint32_t r2 = CALL(Field_DestroyBy, (uint32_t)self, mask);
    return r2 & 0xffff0000u;
}
