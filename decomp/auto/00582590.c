#include "../decomp.h"

/* Whether the trap Shift can be used to turn an attack on another monster */
GAME_FN(0x582590, CDECLCALL, uint32_t, CanUse_Shift, (uint32_t effect, uint32_t cause)) {
    if (cause != 0) {
        if (CALL(Effect_TargetsMonster, cause) != 0) {
            uint16_t from = *(const uint16_t *)(cause + 2);
            uint16_t shift_player = (uint16_t)(*(const uint8_t *)(effect + 2) & 1);
            uint16_t attacker = (uint16_t)(((from >> 14) & 1) ^ (from & 1));
            if (attacker != shift_player) {
                uint32_t cause_kind = *(const uint16_t *)cause;
                if (CALL(Card_IsMonster, cause_kind) == 0) {
                    uint32_t target = CALL(Effect_GetTarget, cause, 0);
                    uint8_t shift_player = (uint8_t)(*(const uint8_t *)(effect + 2) & 1);
                    if ((uint8_t)target == shift_player) {
                        uint32_t spot = CALL(Effect_GetTarget, cause, 0);
                        uint8_t target_place = (uint8_t)((spot >> 8) & 0xff);
                        if (target_place <= 4) {
                            for (int32_t place = 0; place < 5; place++) {
                                uint32_t player = *(const uint8_t *)(effect + 2) & 1u;
                                if (CALL(Place_CanBeTargeted, player, (uint32_t)place) != 0) {
                                    player = *(const uint8_t *)(effect + 2) & 1u;
                                    if (CALL(Effect_CanRetarget, cause, player, (uint32_t)place) != 0) {
                                        return 2;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    uint16_t from = *(const uint16_t *)(effect + 2);
    if ((from & 0xfc0) == 0x480) {
        uint16_t player = (uint16_t)(from & 1);
        uint16_t value_byte0 = *(const uint8_t *)(effect + 0x10);
        if (value_byte0 != player) {
            uint16_t value_byte2 = *(const uint8_t *)(effect + 0x12);
            if (value_byte2 == player) {
                return 1;
            }
        }
    }
    return 0;
}
