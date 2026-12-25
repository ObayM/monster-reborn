#include "../types/duel_field.h"

/* Releases held keys and lets the subobject at game + 0x248 leave the duel screen. */
GAME_FN(0x44db90, THISCALL, uint32_t, DuelField_Exit, (DuelField *self, uint32_t unused)) {
    CALL(KeyBindings_IgnoreUntilUpdate, self->game + 0x410);
    uint32_t game = self->game;
    (void)unused;
    return VCALL(game + 0x248, 0x18);
}
