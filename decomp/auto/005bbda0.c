#include "../types/duel.h"

/* whether the card behind an effect on the chain goes to the graveyard once the chain is done */
GAME_FN(0x5bbda0, CDECLCALL, uint32_t, Chain_GoesToGrave, (Effect *effect)) {
    if ((effect->from & 0x3000) != 0x2000) {
        if (effect->to_grave) {
            return 1;
        }

        uint32_t type = CALL(Card_Type, effect->id);
        if ((uint16_t)type < TYPE_TRAP) {
            return 0;
        }

        uint32_t icon = CALL(Card_SpellIcon, effect->id) & 0xffff;
        if ((int32_t)icon >= 2 && (int32_t)icon <= 4) {
            return 0;
        }

        uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;
        if ((int32_t)kind <= KIND_KUNAI_WITH_CHAIN) {
            if (kind == KIND_KUNAI_WITH_CHAIN || kind == KIND_COCOON_OF_EVOLUTION ||
                kind == KIND_SWORDS_OF_REVEALING_LIGHT) {
                return 0;
            }
        } else {
            if (kind == KIND_METALMORPH || kind == KIND_NIGHTMARES_STEELCAGE) {
                return 0;
            }
        }
        return 1;
    }

    return 0;
}
