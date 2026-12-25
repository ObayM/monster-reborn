#include "../cards.h"

/* the start of a turn, one step at a time: what the cards on the table cost or do then. 1 when it's over */
#define UPKEEP Duel_TurnStep   /* the step in the upper half */
#define GO_TO(step) (UPKEEP = (UPKEEP & 0xff) | (step) << 8)
#define NEXT_CARD() ENDING_STEP(ENDING + 1)
#define LIFE(player) COUNT(player, 0)
#define SIDE_BIT(side) ((side) ? 0x8000 : 0)
/* what the cards on the table cost or do at the start of a turn, one step at a time. 1 when it's over */
GAME_FN(0x5a8090, CDECLCALL, uint32_t, StandbyPhase_Run, (void))
{
    char text[0x80], line[0x100];
    uint32_t player = TURN_OF;
    uint32_t skip = PLAYER_OF(player)->places[PLACE_ITSELF].state
        & (1 << PLAYER_FLAG_SKIP_STANDBY | 1 << PLAYER_FLAG_SKIP_TURN);
    switch (UPKEEP >> 8) {
    case 0:
        if (skip) { GO_TO(0xc8); return 0; }
        CALL(Event_Post, SIDE_BIT(player) | EVENT_SHOW_STANDBY_PHASE, 0, 0, 0);
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) &= 0x8000;
        UPKEEP += 0x100;
        return 0;
    case 1:
        while (GAME_VAR(uint8_t, ADDR(Duel_ListState)) < 0x1b) {
            if (!CALL_CDECL(GAME_VAR(uint32_t, ADDR(StandbyPhase_List) + GAME_VAR(uint8_t, ADDR(Duel_ListState)) * 4), player)) return 0;
            GAME_VAR(uint16_t, ADDR(Duel_ListState)) &= 0x80ff;
            GAME_VAR(uint8_t, ADDR(Duel_ListState))++;
        }
        GO_TO(0x64);
        return 0;
    case 0x64:
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) &= 0x80ff;
        UPKEEP += 0x100;
        /* fall through */
    case 0x65:
        for (; ENDING < 10; NEXT_CARD()) {
            uint32_t i = ENDING;
            Place *place = PLACE_OF(player, i);
            if (!place->card.id || !place->face_up) continue;
            uint32_t id = place->card.id;
            switch (KIND(id)) {
            case KIND_MIRROR_WALL: case KIND_MESSENGER_OF_PEACE: case KIND_IMPERIAL_ORDER:
            case KIND_MASK_OF_BRUTALITY: case KIND_FAIRY_BOX: {
                uint32_t kind = CALL(Card_Kind, id);
                if (LIFE(player) > (int)CALL(Card_UpkeepCost, kind)) { GO_TO(0x6e); return 0; }
                break;
            }
            case KIND_THE_REGULATION_OF_TRIBE: case KIND_MAJESTIC_MECH_OHKA:
                if ((int)CALL(Field_CountTributes, player, i << 8 | player) > 0) { GO_TO(0x78); return 0; }
                break;
            default:
                continue;
            }
            CALL(Place_Destroy, player, i, 0, id);
        }
        GO_TO(0xc8);
        return 0;
    case 0x6e: {
        uint32_t id = PLACE_OF(player, ENDING)->card.id;
        if (IS_COMPUTER(player)) {
            ANSWER = 1;
            uint32_t kind = KIND(id);
            if (kind == KIND_MIRROR_WALL) ANSWER = LIFE(player) > 6000;
            else if (kind == KIND_IMPERIAL_ORDER) ANSWER = (int)CALL(Cpu_CompareFields, player) <= 0;
        } else {
            CALL(Format_ExpandString, text, 0xe8, CALL(Card_Name, id));
            uint32_t cost = CALL(Card_UpkeepCost, CALL(Card_Kind, id));
            CALL(Format_PercentD, line, text, cost);
            SHOW(line);
            YES_OR_NO(1, 0);
        }
        CALL(Event_ShowEffect, player, id, ENDING);
        UPKEEP += 0x100;
        return 0;
    }
    case 0x6f: {
        uint32_t i = ENDING;
        uint32_t id = PLACE_OF(player, i)->card.id;
        if (ANSWER) CALL(Player_PayLife, player, CALL(Card_UpkeepCost, CALL(Card_Kind, id)));
        else CALL(Place_Destroy, player, i, 0, id);
        NEXT_CARD();
        GO_TO(0x65);
        return 0;
    }
    case 0x78:
        if (IS_COMPUTER(player)) ANSWER = 0;
        else {
            uint32_t id = PLACE_OF(player, ENDING)->card.id;
            CALL(Format_ExpandString, line, 0xe9, CALL(Card_Name, id));
            SHOW(line);
            YES_OR_NO(1, 0);
        }
        UPKEEP += 0x100;
        return 0;
    case 0x79: {
        if (ANSWER) { UPKEEP += 0x100; return 0; }
        uint32_t i = ENDING;
        CALL(Place_Destroy, player, i, 0, PLACE_OF(player, i)->card.id);
        NEXT_CARD();
        GO_TO(0x65);
        return 0;
    }
    case 0x7a: {
        if (CANCELLED) { GO_TO(0x78); return 0; }
        if (!CALL(Pick_ClickedOn, 0xf000f0)) return 0;
        uint32_t side = Cursor_Player, place = Cursor_Index + Cursor_Place;
        if (!CALL(Place_CanTribute, player, side, place) || side == player && place == ENDING
            || !CALL(Pick_IsConfirmed)) return 0;
        CALL(Place_Tribute, Cursor_Player, Cursor_Index);
        NEXT_CARD();
        GO_TO(0x65);
        return 0;
    }
    case 0xc8:
        for (uint32_t i = 0; i < 5; i++) {
            Place *place = PLACE_OF(player, i);
            if (place->card.id && place->face_up && KIND(place->card.id) == KIND_CASTLE_OF_DARK_ILLUSIONS)
                CALL(Standby_CastleOfDarkIllusions, player, i);
        }
        CALL(Field_RunCastleOfDarkIllusions, player);
        for (uint32_t i = 5; i < 10; i++) {
            Place *place = PLACE_OF(player, i);
            if (!place->card.id || !place->face_up) continue;
            uint32_t kind = KIND(place->card.id);
            if (kind == KIND_GERM_INFECTION || kind == KIND_STIM_PACK)
                CALL(Event_Post, SIDE_BIT(player) | EVENT_COUNT_TURNS, i, 1, 0);
        }
        for (uint32_t i = 5; i < 10; i++) {
            uint32_t other = 1 - player;
            Place *place = PLACE_OF(other, i);
            if (!place->card.id || !place->face_up || KIND(place->card.id) != KIND_BLAST_SPHERE) continue;
            uint16_t on = CALL(Place_AttachedTo, other, i);
            if (on == 0xffff) continue;
            uint32_t slot = CALL(Place_FindLink, on & 0xff, on >> 8, other, i);
            if ((FIELD(uint8_t, PLACE(on & 0xff, on >> 8), 0x4c + slot * 2) & 0xf) == LINK_EQUIP)
                CALL(Event_Post, SIDE_BIT(other) | EVENT_COUNT_TURNS, i, 1, 0);
        }
        CALL(Player_ChangeFlag, player, PLAYER_FLAG_SKIP_STANDBY, 0);
        UPKEEP += 0x100;
        return 0;
    }
    return 1;
}
