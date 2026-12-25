#include "../types/side_balance.h"

/* adds to the balance, and when it moves from zero or below up to zero, resets the panel flip time */
GAME_FN(0x476d20, THISCALL, uint32_t, SideBalance_Add, (SideBalance *self, int32_t delta)) {
    int32_t old = self->balance;
    int32_t sum = old + delta;

    if (sum <= 15) {
        if (old <= 0 && sum >= 0) {
            int32_t front = self->front;
            self->back = front;
            self->front = (front - 1) & 1;

            CALL(SideBalance_SetPanel, self, 0, sum == 0 ? 3 : 2);

            int32_t balance = self->balance;
            CALL(SideBalance_SetPanel, self, 1, balance == 0 ? 6 : 7);
            self->time = 0;
        }

        self->previous = self->balance;
        self->balance = self->balance + delta;
        return (uint32_t)self->balance;
    }

    return (uint32_t)old;
}
