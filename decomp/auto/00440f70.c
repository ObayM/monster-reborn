#include "../types/dialogs.h"

/* says the coin has stopped moving once its timer reached 16 */
GAME_FN(0x440f70, THISCALL, uint32_t, CoinDialog_IsIdle, (CoinDialog *self)) {
    return self->chosen_time >= 0x10;
}
