#include "../types/std.h"

/* 1 while the dialog on the duel field is open: its object answers through vtable slot 1 */
GAME_FN(0x40ca70, CDECLCALL, uint32_t, Selection_IsOpen, (void)) {
    uint32_t dialog = FIELD(uint32_t, DuelField_Instance, 0x1308);
    if (dialog != 0 && (VCALL(dialog, 4) & 0xff) != 0)
        return 1;
    return 0;
}
