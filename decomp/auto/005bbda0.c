#include "../types/duel.h"

/* whether the card behind an effect on the chain goes to the graveyard once the chain is done */
GAME_FN(0x5bbda0, CDECLCALL, uint32_t, Chain_GoesToGrave, (uint8_t *effect)) {
    uint32_t value;

    value = (uint32_t)*(volatile uint16_t *)(effect + 2);
    if ((value & 0x3000) != 0x2000) {
        if ((*(volatile uint8_t *)(effect + 4) & 8) != 0) {
            return 1;
        }

        value = CALL(Card_Type, (uint32_t)*(volatile uint16_t *)(effect + 0));
        if ((uint16_t)value < TYPE_TRAP) {
            return 0;
        }

        value = CALL(Card_SpellIcon, (uint32_t)*(volatile uint16_t *)(effect + 0));
        value &= 0xffff;
        if ((int32_t)value >= 2 && (int32_t)value <= 4) {
            return 0;
        }

        value = CALL(Card_Kind, (uint32_t)*(volatile uint16_t *)(effect + 0));
        value &= 0xffff;
        if ((int32_t)value <= KIND_KUNAI_WITH_CHAIN) {
            if (value == KIND_KUNAI_WITH_CHAIN || value == KIND_COCOON_OF_EVOLUTION ||
                value == KIND_SWORDS_OF_REVEALING_LIGHT) {
                return 0;
            }
        } else {
            if (value == KIND_METALMORPH || value == KIND_NIGHTMARES_STEELCAGE) {
                return 0;
            }
        }
        return 1;
    }

    return 0;
}
