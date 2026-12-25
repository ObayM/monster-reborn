#include "../types/duel.h"

/* Works on the monster that is in a fight: Fighter1_Flags holds its spot, Fighter2's lies 16 bytes below. */
GAME_FN(0x58de30, CDECLCALL, uint32_t, Run_DestructionPunch, (Effect *effect)) {
    if (effect->negated) return 0;

    uint32_t turn = DUEL.phase.player;
    uint16_t fighter = GAME_VAR(uint16_t, ADDR(Fighter1_Flags) - (turn << 4));
    Place *fighter_place = PLACE_OF(fighter & 1, (fighter >> 1) & 7);

    if (fighter_place->card.id != 0)
        return CALL(Event_AddLink, effect->player, effect->id, TABLE_SPOT(fighter & 1, (fighter >> 1) & 7), LINK_MARK) & 0xffff0000;
    return fighter_place->card.word & 0xffff0000;
}
