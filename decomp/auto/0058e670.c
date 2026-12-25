#include "../decomp.h"

/* Handles mode-dependent player flag updates and returns the masked call result. */
GAME_FN(0x58e670, CDECLCALL, uint32_t, ModeFlagUpdate_58e670, (uint8_t *self)) {
    uint32_t side;
    uint32_t mode;
    uint32_t r;
    uint32_t t;

    if ((self[4] & 4) == 0) {
        mode = *(volatile uint8_t *)&GAME_VAR(uint8_t, Ask_RunStep);
        if (mode >= 0x7cu && mode <= 0x80u) {
            if (mode == 0x7cu) {
                CALL(Trigger_Release);
                goto default_path;
            }

            if (mode == 0x80u) {
                side = (*(volatile uint8_t *)(self + 2)) & 1u;
                r = CALL(Field_CountFreeZones, side);
                if ((int32_t)r < 4) {
                    return r & 0xffff0000u;
                }

                side = (*(volatile uint8_t *)(self + 2)) & 1u;
                t = CALL(Player_CanSpecialSummon, side);
                if (t == 0) {
                    return 0;
                }

                side = (*(volatile uint8_t *)(self + 2)) & 1u;
                if ((*(volatile uint32_t *)&GAME_VAR(uint32_t, Player_State + side * 0xd44u)
                     & 0x10000u) != 0) {
                    return 0;
                }

                CALL(Trigger_Hold);
            }

            side = (*(volatile uint8_t *)(self + 2)) & 1u;
            t = CALL(Field_CountFreeZones, side);
            if (t != 0) {
                r = CALL(Card_FromKind, 0x782u);
                side = (*(volatile uint8_t *)(self + 2)) & 1u;
                *(uint32_t *)((uint8_t *)guest_frame() + 0x8) =
                    (side << 12) | (r & 0xfffu);
                CALL(Summon_Special, side, (uint8_t *)guest_frame() + 0x8,
                           1u, 1u, 1u, 0u, 0u);
                return (uint32_t)(*(volatile uint8_t *)&GAME_VAR(uint8_t, Ask_RunStep)) - 1u;
            }
        }
    }

default_path:
    side = (*(volatile uint8_t *)(self + 2)) & 1u;
    CALL(Player_ChangeFlag, side, 0x14u, 1u);
    side = (*(volatile uint8_t *)(self + 2)) & 1u;
    r = CALL(Player_ChangeFlag, side, 0x15u, 1u);
    return r & 0xffff0000u;
}
