#include "../types/duel.h"

/* Last Will: only on its own in the main phase of the player it belongs to, after one of his monsters went to the graveyard */
GAME_FN(0x581050, CDECLCALL, uint32_t, CanUse_LastWill, (Effect *effect, Effect *cause)) {
    uint16_t from = effect->from;

    if ((from & 0x3000) != 0x2000)
        return 1;
    if (cause)
        return 0;
    if ((from ^ Duel_Phase) & 1)
        return 0;
    if (DUEL.flags & 1u << DUEL_FLAG_IN_DAMAGE)
        return 0;
    if (CALL(Player_CanSpecialSummon, from & 1) == 0)
        return 0;

    uint32_t player = FIELD(uint8_t, effect, 2) & 1;
    if (CALL(Field_CountFreeZones, player) == 0)
        return 0;

    player = FIELD(uint8_t, effect, 2) & 1;
    if ((GAME_VAR(uint32_t, ADDR(Player_State) + player * 0xd44) & 0x01000000) == 0)
        return 0;

    uint32_t card_id = CALL(Card_Kind, effect->id);
    player = FIELD(uint8_t, effect, 2) & 1;
    if (CALL(Player_HasMark, player, card_id) == 0)
        return 0;

    card_id = CALL(Card_Kind, effect->id);
    player = FIELD(uint8_t, effect, 2) & 1;
    if (CALL(Selection_Build, player, card_id, 0) == 0)
        return 0;

    return 1;
}
