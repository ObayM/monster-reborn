#include "../cards.h"

/* marks which cards may use their effect this turn */
GAME_FN(0x5740e0, CDECLCALL, uint32_t, Command_ReadyCards, (void))
{
    uint32_t player = PLAYER, busy = CALL(PhaseButtons_IsCurrentBusy);
    if (busy) return busy;
    for (uint32_t side = 0; side < 2; side++)
        for (uint32_t i = 0; i < 5; i++) {
            uint8_t *card = PLACE(side, i);
            if (!(card[6] & 2)) continue;
            switch ((uint16_t)CALL(Card_Kind, ID(card))) {
            case KIND_TIME_WIZARD: case KIND_THE_CLAW_OF_HERMOS: case KIND_MILLA_THE_TEMPORAL_MAGICIAN:
            case KIND_RELINQUISHED: case KIND_BARREL_DRAGON: case KIND_THE_EYE_OF_TIMAEUS:
            case KIND_THOUSAND_EYES_RESTRICT: case KIND_GOBLIN_ELITE_ATTACK_FORCE: case KIND_BAZOO_THE_SOUL_EATER:
                card[7] |= 2;
            }
        }
    for (uint32_t side = 0; side < 2; side++) {
        uint32_t any = CALL(Field_CountActiveBoth, KIND_ANTI_SPELL_FRAGRANCE);
        for (uint32_t i = 5; i < 11; i++) {
            uint8_t *card = PLACE(side, i);
            if (!ID(card) || card[6] & 2) continue;
            uint16_t kind = (uint16_t)CALL(Card_Type, ID(card));
            if (kind == TYPE_TRAP || kind == TYPE_SPELL && (side == player || !any)) card[7] |= 4;
        }
    }
    return END_COMMAND();
}
