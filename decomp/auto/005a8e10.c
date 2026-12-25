#include "../types/duel.h"

/* 1 when a card was discarded or none fits. Flags: 1 monsters, 4 no spells, 8 spells only, 0x10 as a cost */
GAME_FN(0x5a8e10, CDECLCALL, uint32_t, Discard_PickCard, (uint32_t flags)) {
    uint32_t monsters = flags & 1;
    uint32_t to_grave = flags & 2;
    uint32_t no_spells = flags & 4;
    uint32_t spells_only = flags & 8;
    uint32_t as_cost = flags & 0x10;
    uint32_t player = SEATS.viewer;

    if (PLAYER_OF(player)->hand_count == 0)
        return 1;

    for (uint32_t i = 0; i < PLAYER_OF(player)->hand_count; i++) {
        Card *card = &PLAYER_OF(player)->hand[i];
        uint32_t kind = card->id;
        if (kind != 0
            && (monsters == 0 || CALL(Card_IsMonster, kind) != 0)
            && (spells_only == 0 || (uint16_t)CALL(Card_Type, kind) == TYPE_SPELL)
            && (no_spells == 0 || (uint16_t)CALL(Card_Type, kind) != TYPE_SPELL)
            && CALL(Hand_IsParasite, player, card) == 0) {
            if (CALL(Pick_ClickedOn, 1) == 0)
                return 0;
            Card *picked = &PLAYER_OF(player)->hand[Cursor_Index];
            uint32_t picked_kind = picked->id;
            uint32_t fits = 1;
            if (monsters != 0 && CALL(Card_IsMonster, picked_kind) == 0)
                fits = 0;
            if (spells_only != 0 && (uint16_t)CALL(Card_Type, picked_kind) != TYPE_SPELL)
                fits = 0;
            if (no_spells != 0 && (uint16_t)CALL(Card_Type, picked_kind) == TYPE_SPELL)
                fits = 0;
            if (CALL(Hand_IsParasite, player, picked) == 0 && fits && CALL(Pick_IsConfirmed) != 0) {
                if (as_cost != 0) {
                    CALL(Hand_Use, player, Cursor_Index);
                    return 1;
                }
                CALL(Hand_Discard, player, Cursor_Index, to_grave);
                return 1;
            }
            return 0;
        }
    }
    return 1;
}
