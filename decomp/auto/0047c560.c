#include "../types/life_display.h"

/* counts the pending change off by hundreds, tens and ones, moving the displayed life points along */
GAME_FN(0x47c560, THISCALL, void, LifeDisplay_Update, (LifeDisplay *display)) {
    int32_t change = display->change;
    int32_t negated = change < 0;
    int32_t amount;
    int32_t step;
    int32_t abs_change;
    int32_t life;
    int32_t blink;

    display->count_time = ((display->blink != 0) + display->count_time + 1) & 0x7f;

    amount = negated ? (int32_t)(0u - (uint32_t)change) : change;

    if (display->time < 0x100) {
        display->time = display->time + 8;
    } else if (display->hold == 0) {
        if (amount >= 100) {
            amount = amount - 100;
            step = negated ? -100 : 100;
            display->life = display->life + step;
            CALL(Player_ChangeLife, display->player, (uint32_t)step);
        } else if (amount >= 10) {
            amount = amount - 10;
            step = negated ? -10 : 10;
            display->life = display->life + step;
            CALL(Player_ChangeLife, display->player, (uint32_t)step);
        } else if (amount >= 1) {
            amount = amount - 1;
            step = negated ? -1 : 1;
            display->life = display->life + step;
            CALL(Player_ChangeLife, display->player, (uint32_t)step);
        }
    }

    change = display->change;
    abs_change = change < 0 ? (int32_t)(0u - (uint32_t)change) : change;
    if (amount != abs_change) {
        display->blink = 0x1f;
    }
    if (negated) {
        amount = (int32_t)(0u - (uint32_t)amount);
    }
    life = display->life;
    display->change = amount;
    if (life < 0) life = 0;
    display->life = life;
    if (life > 0xffff) life = 0xffff;
    display->life = life;

    blink = display->blink;
    display->blink = blink - (blink > 0);
}
