#include "../types/duel.h"

GAME_FN(0x5A4AB0, CDECLCALL, uint32_t, EndPhase_InsectQueen, (uint32_t player)) {
    uint32_t list_state = Duel_ListState;
    if ((list_state & 0x7f00) >= 0xa00) {
        return 1;
    }
    for (;;) {
        uint32_t entry = (list_state >> 8) & 0x7f;
        uint32_t place = entry % 5;
        uint32_t player_to_check = (entry / 5) ^ player;
        uint32_t candidate = PLACE_OF(player_to_check, place)->card.id;
        uint32_t can_summon = 0;
        if (CALL(Place_HasActive, player_to_check, place, KIND_INSECT_QUEEN) != 0 &&
                CALL(Place_HasMark, player_to_check, place, KIND_INSECT_QUEEN) != 0) {
            int32_t free_zone = (int32_t)CALL(Field_FindFreeZone, player_to_check);
            if (free_zone >= 0 && CALL(Player_CanSpecialSummon, player_to_check) != 0) {
                can_summon = 1;
            }
        }
        if (can_summon) {
            uint32_t card_id = CALL(Card_FromKind, KIND_INSECT_MONSTER_TOKEN);
            uint32_t slot_value = (card_id & 0xfff) | ((player_to_check & 1) << 12);
            /* the original reuses its incoming argument slot as the buffer passed below */
            uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0x14);
            *slot = slot_value;
            CALL(Event_ShowEffect, player_to_check, candidate, place);
            CALL(Summon_Special, player_to_check, slot, 1, 0, 1, 0, 0);
            CALL(Place_PostMarkDrop, player_to_check, place, KIND_INSECT_QUEEN, 0);
            return 0;
        }
        uint32_t current = Duel_ListState;
        uint32_t increment = (((current & 0xff00) + 0x100) ^ current) & 0x7f00;
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) = (uint16_t)((uint16_t)current ^ (uint16_t)increment);
        list_state = Duel_ListState;
        if ((list_state & 0x7f00) >= 0xa00) {
            return 1;
        }
    }
}
