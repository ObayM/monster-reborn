#include "../types/duel.h"

/* what using this card costs in life points */
GAME_FN(0x57c450, CDECLCALL, uint32_t, Card_LifeCost, (uint32_t player, uint32_t card)) {
    uint32_t kind = CALL(Card_Kind, card) & 0xffff;
    switch (kind) {
    case KIND_MONSTER_EYE:
    case KIND_TOON_WORLD:
    case KIND_SEVEN_TOOLS_OF_THE_BANDIT:
    case KIND_CONFISCATION:
    case KIND_DELINQUENT_DUO:
    case KIND_SEAL_OF_THE_ANCIENTS:
        return 1000;
    case KIND_CYBER_STEIN:
        return 5000;
    case KIND_GALE_DOGRA:
        return 3000;
    case KIND_ULTIMATE_OFFERING:
    case KIND_INSPECTION:
        return 500;
    case KIND_PREMATURE_BURIAL:
        return 800;
    case KIND_SOLEMN_JUDGMENT:
    case KIND_DARK_MAGIC_CURTAIN:
        return CALL(Half_RoundDown, PLAYER_OF(player)->life);
    default:
        return 0;
    }
}
