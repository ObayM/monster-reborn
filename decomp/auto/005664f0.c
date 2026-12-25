#include "../decomp.h"

/* sets a flag byte at offset 0x5c8 on this object */
GAME_FN(0x5664f0, THISCALL, void, KeyBindings_IgnoreUntilUpdate, (char *self)) {
    *(volatile uint8_t *)(self + 0x5c8) = 1;
}
