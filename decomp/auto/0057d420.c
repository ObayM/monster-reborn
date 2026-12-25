#include "../decomp.h"

/* checks a per-unit flag/status word and advances a global 2-byte state machine */
GAME_FN(0x57d420, CDECLCALL, int32_t, sub_57d420, (uint32_t param_1)) {
    uint16_t unit = *(const volatile uint16_t *)(param_1 + 2);
    uint32_t bit = (uint32_t)unit & 1u;
    uint32_t flags = ((uint32_t)*(volatile uint8_t *)Duel_Seats >> 1) & 3u;
    if (((flags >> bit) & 1u) != 0) {
        uint32_t other = (~bit) & 1u;
        uint32_t v_other = *(volatile uint16_t *)(Player_LifePoints + other * 0xd44u);
        uint32_t v_this = *(volatile uint16_t *)(Player_LifePoints + bit * 0xd44u);
        if (v_this <= v_other + 1000u) {
            return -1;
        }
        return 1;
    }
    uint32_t state = (*(volatile uint32_t *)Ask_CostStep & 0xffffu) >> 8;
    if (state == 0) {
        CALL(Dialog_SetText, 0x1d);
        CALL(Dialog_SetKind, 1, 0);
        uint32_t d = *(volatile uint32_t *)Ask_CostStep;
        uint32_t hi = (d & 0xff00u) + 0x100u;
        uint32_t lo = d & 0xffu;
        *(volatile uint16_t *)Ask_CostStep = (uint16_t)(hi ^ lo);
        return 0;
    }
    if (state == 1) {
        if (*(volatile uint16_t *)Dialog_Answer != 0) {
            CALL(Player_PayLife, bit, 2000);
            return 1;
        }
        return -1;
    }
    return 0;
}
