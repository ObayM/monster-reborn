#include "../types/cursor.h"

/* The computer pays 2000 life points only if that leaves it above the other player's life plus 1000. */
GAME_FN(0x57d420, CDECLCALL, int32_t, Cost_NeedleBall, (uint32_t effect)) {
    uint16_t from = *(const volatile uint16_t *)(effect + 2);
    uint32_t player = (uint32_t)from & 1u;
    uint32_t computer_flags = ((uint32_t)*(volatile uint8_t *)ADDR(Duel_Seats) >> 1) & 3u;
    if (((computer_flags >> player) & 1u) != 0) {
        uint32_t other = (~player) & 1u;
        uint32_t other_life = *(volatile uint16_t *)(ADDR(Player_LifePoints) + other * 0xd44u);
        uint32_t own_life = *(volatile uint16_t *)(ADDR(Player_LifePoints) + player * 0xd44u);
        if (own_life <= other_life + 1000u) {
            return -1;
        }
        return 1;
    }
    uint32_t state = (*(volatile uint32_t *)ADDR(Ask_CostStep) & 0xffffu) >> 8;
    if (state == 0) {
        CALL(Dialog_SetText, 0x1d);
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        uint32_t step = *(volatile uint32_t *)ADDR(Ask_CostStep);
        uint32_t bumped = (step & 0xff00u) + 0x100u;
        uint32_t low = step & 0xffu;
        *(volatile uint16_t *)ADDR(Ask_CostStep) = (uint16_t)(bumped ^ low);
        return 0;
    }
    if (state == 1) {
        if (*(volatile uint16_t *)ADDR(Dialog_Answer) != 0) {
            CALL(Player_PayLife, player, 2000);
            return 1;
        }
        return -1;
    }
    return 0;
}
