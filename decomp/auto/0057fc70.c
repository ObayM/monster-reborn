#include "../types/duel.h"

/* the card lying in a place on the table, 0 when the place is empty */
#define CARD_AT(player, place) (GAME_VAR(uint16_t, ADDR(Place_Card) + (place) * sizeof(Place) + (player) * sizeof(Player)) & 0xfffu)

/* These cards need a face-down trap to work on. Bait Doll also asks whether a card that is no trap could be used */
GAME_FN(0x57fc70, CDECLCALL, uint32_t, CanUse_FakeTrap, (uint8_t *asking, uint8_t *answered, uint32_t part))
{
    Effect *effect = (Effect *)asking;
    Effect *cause = (Effect *)answered;

    if (part != 0 || cause == 0)
        return 0;

    uint16_t cause_from = cause->from;
    if ((((cause_from >> 14) & 1u) ^ (cause_from & 1u)) == (FIELD(uint8_t, effect, 2) & 1u))
        return 0;

    switch (CALL(Card_Kind, cause->id) & 0xffff) {
    case KIND_TOY_MAGICIAN:
    case KIND_TRAP_MASTER:
    case KIND_REMOVE_TRAP:
    case KIND_MYSTICAL_SPACE_TYPHOON:
    case KIND_GUST:
    case KIND_DRIVING_SNOW: {
        uint32_t target = CALL(Effect_GetTarget, cause, 0);
        uint32_t player = target & 0xff;
        uint32_t place = (target >> 8) & 0xff;
        uint32_t card = CARD_AT(player & 1, place);
        if (card == 0)
            return 0;
        uint16_t from = effect->from;
        if (player == (from & 1u) && place == ((from >> 1) & 0x1fu))
            return 0;
        return (uint16_t)CALL(Card_Type, card) == TYPE_TRAP;
    }

    case KIND_HARPIES_FEATHER_DUSTER:
    case KIND_HEAVY_STORM:
    case KIND_GRYPHON_WING:
    case KIND_FINAL_DESTINY:
        for (uint32_t place = PLACE_SPELL; place < PLACE_FIELD; ++place) {
            uint16_t from = effect->from;
            uint32_t card = CARD_AT(from & 1u, place);
            if (card != 0 && place != ((from >> 1) & 0x1fu) && (uint16_t)CALL(Card_Type, card) == TYPE_TRAP)
                return 1;
        }
        return 0;

    case KIND_TIGER_DRAGON:
        for (uint32_t i = 0; i < 2; ++i) {
            uint32_t target = CALL(Effect_GetTarget, cause, i);
            uint32_t player = target & 0xff;
            uint32_t place = (target >> 8) & 0xff;
            uint32_t card = CARD_AT(player & 1, place);
            if (card == 0)
                continue;
            uint16_t from = effect->from;
            if (player == (from & 1u) && place == ((from >> 1) & 0x1fu))
                continue;
            if ((uint16_t)CALL(Card_Type, card) == TYPE_TRAP)
                return 1;
        }
        return 0;

    case KIND_BAIT_DOLL: {
        uint32_t target = CALL(Effect_GetTarget, cause, 0);
        uint32_t player = target & 0xff;
        uint32_t place = (target >> 8) & 0xff;
        uint32_t card = CARD_AT(player & 1, place);
        if (card == 0)
            return 0;
        uint16_t from = effect->from;
        if (player == (from & 1u) && place == ((from >> 1) & 0x1fu))
            return 0;
        if ((uint16_t)CALL(Card_Type, card) == TYPE_TRAP)
            return 1;
        CALL(Place_CanUseSet, player, place, card);
        return 0;
    }

    default:
        return 0;
    }
}
