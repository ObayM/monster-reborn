#include "../types/side_balance.h"

/* subtracts from the balance, and when it moves from zero or above down to zero, resets the panel flip time */
GAME_FN(0x476db0, THISCALL, uint32_t, SideBalance_Subtract, (SideBalance *self, int32_t delta)) {
    int32_t cur = self->balance;
    int32_t diff = cur - delta;

    if (diff >= -15) {
        if (cur >= 0 && diff <= 0) {
            self->back = self->front;
            self->front = (self->front - 1) & 1;

            CALL(SideBalance_SetPanel, self, 0, diff == 0 ? 3 : 4);
            int32_t panel_balance = self->balance;
            CALL(SideBalance_SetPanel, self, 1, panel_balance == 0 ? 6 : 5);
            self->time = 0;
        }

        int32_t old_balance = self->balance;
        self->previous = old_balance;
        uint32_t new_balance = (uint32_t)old_balance - (uint32_t)delta;
        self->balance = new_balance;
        return new_balance;
    }

    return (uint32_t)diff;
}
