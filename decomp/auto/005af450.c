#include "../types/duel.h"

/* a discard that fits what is asked: monsters only, spells only, or no spells */
GAME_FN(0x5af450, CDECLCALL, int32_t, Cpu_PickDiscardOf,
        (uint32_t side, int32_t monsters_only, int32_t no_spells, int32_t spells_only)) {
    if (CALL(Hand_HasEnough, side, 1, 0, monsters_only, spells_only) == 0)
        return -1;

    Player *p = PLAYER_OF(side);
    int32_t slot = (int32_t)CALL(Cpu_PickDiscard, side);
    if (slot < 0)
        slot = (int32_t)CALL(Rand_Range, p->hand_count);

    for (;;) {
        Card *card = &p->hand[slot];
        uint32_t id = card->id;
        uint32_t ok = 1;

        if (monsters_only != 0 && CALL(Card_IsMonster, id) == 0)
            ok = 0;
        if (spells_only != 0 && (uint16_t)CALL(Card_Type, id) != TYPE_SPELL)
            ok = 0;
        if (no_spells != 0 && (uint16_t)CALL(Card_Type, id) == TYPE_SPELL)
            ok = 0;

        if (CALL(Hand_IsParasite, side, &card->word) == 0 && ok != 0)
            break;
        slot = (int32_t)CALL(Rand_Range, p->hand_count);
    }
    return slot;
}
