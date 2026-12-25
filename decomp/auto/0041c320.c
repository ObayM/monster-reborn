#include "../types/popup.h"

GAME_FN(0x41c320, THISCALL, uint32_t, Control_CallBothHooks, (Control *self, uint32_t arg)) {
    uint32_t first = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 0x18), self, arg);
    return CALL_THIS(FIELD(uint32_t, FIELD(volatile uint32_t, self, 0), 0x1c), self, arg) | first;
}
