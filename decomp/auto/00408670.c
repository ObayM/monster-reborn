#include "../decomp.h"

/* clears a state slot selected by bit 0 of a global, resets two objects, and clears a global flag bit */
GAME_FN(0x408670, CDECLCALL, uint32_t, Command_ClearBattleDisplay, (void)) {
    uint32_t sel = Battle_State & 1;
    uint32_t object = (uint32_t)DuelField_Instance;

    *(uint32_t *)(0xa57860u - (sel << 4)) = 0;

    CALL(LifeDisplay_CancelChange, (void *)(object + 0xe68));
    CALL(LifeDisplay_CancelChange, (void *)(object + 0xe68 + 0x40));

    uint32_t flags = Command_State;
    flags &= ~0x4000u;
    Command_State = flags;
    return flags;
}
