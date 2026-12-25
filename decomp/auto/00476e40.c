#include "../types/side_balance.h"

/* shows |balance|-1 and |previous|-1 on the two number labels */
GAME_FN(0x476e40, THISCALL, uint32_t, SideBalance_Update, (SideBalance *self)) {
    int32_t value = self->balance;
    int32_t sign = value >> 31;
    CALL(Label_SetCell, &self->numbers[0], ((value ^ sign) - sign) - 1);

    value = self->previous;
    sign = value >> 31;
    return CALL(Label_SetCell, &self->numbers[1], ((value ^ sign) - sign) - 1);
}
