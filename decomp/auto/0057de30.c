#include "../types/cursor.h"
#include "../types/events.h"

/* Bazoo the Soul-Eater's cost: its player banishes cards from the graveyard, or, while Spirit
 * Elimination's mark is on him, monsters from his own field */
GAME_FN(0x57de30, CDECLCALL, uint32_t, Cost_Bazoo, (Effect *effect)) {
    uint32_t marked;
    uint32_t cost_word;
    uint32_t state;
    uint32_t grave;

    marked = CALL(Player_HasMark, effect->player, KIND_SPIRIT_ELIMINATION);
    cost_word = GAME_VAR(uint32_t, ADDR(Ask_CostStep));
    if (((cost_word & 0xffffu) >> 8) == 0) {
        uint32_t ready = (cost_word & 0xffff0000u) | (uint32_t)effect->from;
        uint32_t place_bits = ((uint32_t)(effect->from & 0xffu) >> 1) & 0x1fu;
        CALL(Event_Post, (ready << 15) | EVENT_SET_EFFECT_READY, place_bits, 0, 0);
        effect->targets[0] = 0;     /* how many cards were banished so far */
        grave = CALL(Player_CanBanishGrave, effect->player);
        if (grave == 0) return 0xffffffffu;
        if (marked == 0) {
            uint32_t kind = CALL(Card_Kind, (grave & 0xffff0000u) | (uint32_t)effect->id);
            if (CALL(Selection_Build, effect->player, kind, 0) == 0) return 0xffffffffu;
            goto pick_from_list;
        }
        goto pick_from_field;
    }
    if (marked == 0) goto pick_from_list;

pick_from_field:
    state = (GAME_VAR(uint32_t, ADDR(Ask_CostStep)) & 0xffffu) >> 8;
    if (state == 0) {
        uint32_t kind = CALL(Card_FromKind, KIND_SPIRIT_ELIMINATION);
        CALL(Event_ShowCard, effect->player, kind);
        CALL(Dialog_SetText, 0x50);     /* "Select a monster to remove from your field." */
        goto advance_step;
    }
    if (state == 1) {
        if (CALL(Field_CountMonsters, effect->player) == 0) return 1;
        if ((Input_Pressed & INPUT_CANCEL) != 0 && effect->targets[0] != 0) return 1;
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, PICK_SET_MONSTER | PICK_MONSTER | PICK_IN_ATTACK | PICK_IN_DEFENSE) == 0)
            return 0;
        Place *place = PLACE_OF(Cursor_Player, Cursor_Index);
        if (place->card.id == 0) return 0;
        if (CALL(Pick_IsConfirmed) == 0) return 0;
        CALL(Place_BanishBy, effect, Cursor_Player, Cursor_Index, 0);
        effect->targets[0] += 1;
        if (effect->targets[0] != 3) return 0;
        return 1;
    }
    return 1;

pick_from_list:
    state = (GAME_VAR(uint32_t, ADDR(Ask_CostStep)) & 0xffffu) >> 8;
    if (state == 0) {
        /* "Select a card from the list that you wish to remove from the @2Graveyard@0." */
        CALL(Dialog_SetText, 0x56);
        goto advance_step;
    }
    if (state == 1) {
        uint32_t kind = CALL(Card_Kind, (uint32_t)effect->id);
        kind &= 0xffffu;
        CALL(Selection_Open, effect->player, 0x1a, kind, 0);
        goto advance_step;
    }
    if (state == 2) {
        uint16_t picked = Dialog_Answer;
        if (picked != 0) {
            uint32_t number = 0;
            do {
                uint32_t entry;
                number = number + 1;
                entry = CALL(Selection_GetEntryByNumber, number);
                CALL(Grave_Banish, effect->player, entry, 0);
                picked = Dialog_Answer;
                if (!((int32_t)number < (int32_t)(uint32_t)picked)) break;
            } while (1);
        }
        effect->targets[0] = picked;
        goto advance_step;
    }
    return 1;

advance_step:
    {
        uint32_t word = GAME_VAR(uint32_t, ADDR(Ask_CostStep));
        uint32_t next = (((word & 0xff00u) + 0x100u) ^ (word & 0xffu)) & 0xffffu;
        Ask_CostStep = (uint16_t)next;
    }
    return 0;
}
