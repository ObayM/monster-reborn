#include "../decomp.h"

/* clears a state slot selected by bit 0 of a global, resets two objects, and clears a global flag bit */
GAME_FN(0x408670, CDECLCALL, uint32_t, sub_408670, (void)) {
    uint32_t sel = GAME_VAR(uint32_t, Battle_State) & 1;
    uint32_t object = GAME_VAR(uint32_t, 0x5f3280);

    *(uint32_t *)(0xa57860u - (sel << 4)) = 0;

    CALL(sub_47c550, (void *)(object + 0xe68));
    CALL(sub_47c550, (void *)(object + 0xe68 + 0x40));

    uint32_t flags = GAME_VAR(uint32_t, Command_State);
    flags &= ~0x4000u;
    GAME_VAR(uint32_t, Command_State) = flags;
    return flags;
}
