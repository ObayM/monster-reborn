#include "../types/duel.h"

/* Jinzo, Sorcerer of Dark Magic, Imperial Order, The Emperor's Holiday and Harpie Lady 2 */
GAME_FN(0x598d70, CDECLCALL, uint32_t, Field_UpdateNegation, (void)) {
    uint32_t no_flip_effects = 0;
    uint32_t lasting_traps_off = (DUEL.flags >> DUEL_FLAG_NO_LASTING_TRAPS_TODAY) & 1;
    uint32_t changed = 0;
    uint32_t no_traps = 0;
    uint32_t no_spells = 0;
    uint32_t no_equips = 0;

    if (CALL(Field_CountActiveBoth, KIND_JINZO) != 0) {
        no_traps = 1;
    } else if (lasting_traps_off == 0) {
        if (CALL(Field_CountFaceUpBoth, KIND_SORCERER_OF_DARK_MAGIC) != 0) {
            no_traps = 1;
        } else {
            if (CALL(Field_CountFaceUpBoth, KIND_IMPERIAL_ORDER) != 0) no_spells = 1;
            if (CALL(Field_CountFaceUpBoth, KIND_THE_EMPERORS_HOLIDAY) != 0) no_equips = 1;
            if (CALL(Field_CountFaceUpBoth, KIND_HARPIE_LADY_2) != 0) no_flip_effects = 1;
        }
    }

    CALL(Duel_ChangeFlag, DUEL_FLAG_NO_TRAPS, no_traps);
    CALL(Duel_ChangeFlag, DUEL_FLAG_NO_SPELLS, no_spells);
    CALL(Duel_ChangeFlag, DUEL_FLAG_NO_EQUIPS, no_equips);
    CALL(Duel_ChangeFlag, DUEL_FLAG_NO_FLIP_EFFECTS, no_flip_effects);

    for (int32_t side = 0; side < 2; side++) {
        uint32_t base = ADDR(Place_Card) + (uint32_t)(side & 1) * 0x351 * 4;
        for (int32_t i = 0; i <= 10; i++, base += 0x90) {
            uint32_t card = GAME_VAR(uint32_t, base) & 0xfff;
            if (card != 0 && (GAME_VAR(uint8_t, base + 6) & 2) != 0) {
                uint32_t negated = CALL(Card_IsNegated, side, i, card);
                uint8_t state = GAME_VAR(uint8_t, base + 0x8c);
                if (negated == 0) {
                    if (state & 0x20) {
                        CALL(Place_ChangeFlag, side, i, PLACE_FLAG_NEGATED, 0);
                        changed = 1;
                        CALL(Field_RunProhibition, side, i);
                    }
                } else if (!(state & 0x20)) {
                    CALL(Place_ChangeFlag, side, i, PLACE_FLAG_NEGATED, 1);
                    changed = 1;
                }
            }
        }
    }
    return changed;
}
