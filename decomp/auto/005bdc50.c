#include "../decomp.h"

/* Builds the starter deck from the built-in table of card kinds: main deck section first, then fusion deck. */
GAME_FN(0x5bdc50, CDECLCALL, void, Deck_MakeStarter, (void)) {
    Deck_MainCount = 0;
    Deck_SideCount = 0;
    Deck_FusionCount = 0;

    /* table cursor in 4-byte steps; the original also lets its high 16 bits ride along into Card_FromKind */
    uint32_t cursor = 1;
    int32_t count = GAME_VAR(int32_t, ADDR(Deck_StarterRecipe));
    if (count > 0) {
        cursor = count + 1;
        uint32_t entry = 0x5dd9b8;
        for (int32_t i = 0; i < count; i++) {
            uint32_t kind = (cursor & 0xffff0000u) | *(uint16_t *)entry;
            entry += 4;
            uint16_t id = (uint16_t)CALL(Card_FromKind, kind);
            *(uint16_t *)(ADDR(Deck_Main) + Deck_MainCount * 2u) = id;
            Deck_MainCount = (uint16_t)(Deck_MainCount + 1);
            uint32_t owned = CALL(Deck_CountCard, 0, id);
            cursor = CALL(Trunk_AddUpTo, id, owned);
            *(uint16_t *)(ADDR(Trunk_Cards) + id * 2u) |= 0x4000;
        }
        cursor = count + 1;
    }

    count = GAME_VAR(int32_t, ADDR(Deck_StarterRecipe) + cursor * 4);
    cursor++;
    if (count > 0) {
        uint32_t entry = ADDR(Deck_StarterRecipe) + cursor * 4;
        for (int32_t i = 0; i < count; i++) {
            uint32_t kind = (cursor & 0xffff0000u) | *(uint16_t *)entry;
            entry += 4;
            uint16_t id = (uint16_t)CALL(Card_FromKind, kind);
            *(uint16_t *)(ADDR(Deck_Fusion) + Deck_FusionCount * 2u) = id;
            Deck_FusionCount = (uint16_t)(Deck_FusionCount + 1);
            uint32_t owned = CALL(Deck_CountCard, 0, id);
            cursor = CALL(Trunk_AddUpTo, id, owned);
            *(uint16_t *)(ADDR(Trunk_Cards) + id * 2u) |= 0x4000;
        }
    }
}
