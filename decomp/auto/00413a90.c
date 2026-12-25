#include "../decomp.h"

/* Gets the attack animation ready for this player's attack. */
GAME_FN(0x413a90, CDECLCALL, void, AttackDisplay_Begin, (int32_t value)) {
    uint32_t base = (uint32_t)AttackDisplay_Instance;
    FIELD(int32_t, (void *)base, 0x18) = value;
    FIELD(uint32_t, (void *)base, 0x10) = 1;
    FIELD(uint32_t, (void *)base, 0x20) = (value == 0);
    FIELD(uint32_t, (void *)base, 0x14) = 0;
    FIELD(uint32_t, (void *)base, 0x24) = 0xffffffff;
    FIELD(uint32_t, (void *)base, 0x1c) = 0xffffffff;
}
