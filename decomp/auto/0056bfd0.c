#include "../types/duel.h"

/* whether the monster attacks the player directly */
GAME_FN(0x56bfd0, CDECLCALL, uint32_t, Monster_AttacksDirectly, (uint32_t player, uint32_t place)) {
    Place *self = PLACE_OF(player, place);
    uint32_t id = self->card.id;

    if (CALL(Card_IsProhibited, id, Card_Serial(self->card.word)) != 0) {
        return 0;
    }

    uint32_t kind = (uint16_t)CALL(Card_Kind, id);

    if (kind < KIND_GOBLIN_BLACK_OPS) {
        switch (kind) {
        case KIND_GEAR_GOLEM_THE_MOVING_FORTRESS:
        case KIND_WATTGIRAFFE:
        case KIND_SONIC_SHOOTER:
        case KIND_JINZO_RETURNER:
        case KIND_SUBMARINEROID:
            return 1;
        default:
            return 0;
        }
    }
    if (kind == KIND_GOBLIN_BLACK_OPS) {
        return 1;
    }

    switch (kind) {
    case KIND_TOON_DARK_MAGICIAN_GIRL:
    case KIND_TOON_GEMINI_ELF:
    case KIND_TOON_SUMMONED_SKULL:
    case KIND_BLUE_EYES_TOON_DRAGON:
        return CALL(Field_HasActiveToon, 1 - player) == 0;
    case KIND_DRILLAGO:
        return CALL(Field_LetsDrillagoPass, 1 - player);
    default:
        return 0;
    }
}
