/* Posting and running events, the replay */
#include "../types/net.h"

GAME_FN(0x578390, CDECLCALL, uint32_t, Event_ShowEffect, (uint32_t player, uint32_t card, uint32_t place)) {
    uint32_t kind = CALL(Card_Kind, card);
    return CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_EFFECT), kind, place, 0);
}

GAME_FN(0x5783c0, CDECLCALL, uint32_t, Event_ShowEffectAt,
        (uint32_t player, uint32_t spot_player, uint32_t card, uint32_t place)) {
    uint32_t spot = (uint8_t)place << 8 | (uint8_t)spot_player;
    uint32_t kind = CALL(Card_Kind, card, spot, 0);
    return CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_EFFECT), kind, spot, 0);
}

GAME_FN(0x578400, CDECLCALL, uint32_t, Event_ShowCard, (uint32_t player, uint32_t card)) {
    uint32_t kind = CALL(Card_Kind, card);
    return CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_CARD), kind, 1, 0);
}

GAME_FN(0x578430, CDECLCALL, uint32_t, Event_ShowFlip, (uint32_t player, uint32_t card)) {
    uint32_t kind = CALL(Card_Kind, card, 1, 0);
    return CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_FLIP), kind, 1, 0);
}

GAME_FN(0x5798f0, CDECLCALL, void, Duel_ChangeFlag, (uint32_t flag, uint32_t on)) {
    if (((Duel_Flags >> (flag & 31)) & 1) != on) {
        CALL(Duel_SetFlag, flag, on);
        CALL(Event_Post, EVENT_SET_DUEL_FLAG, flag, on, 0);
    }
}

GAME_FN(0x579930, CDECLCALL, void, Player_ChangeFlag, (uint32_t player, uint32_t flag, uint32_t on)) {
    uint32_t state = PLAYER_OF(player)->places[PLACE_ITSELF].state;
    if (((state >> (flag & 31)) & 1) != on) {
        CALL(Player_SetFlag, player, flag, on);
        CALL(Event_Post, EVENT_OF(player, EVENT_SET_PLAYER_FLAG), flag, on, 0);
    }
}

GAME_FN(0x579990, CDECLCALL, void, Place_ChangeFlag, (uint32_t player, int32_t place, uint32_t flag, int32_t on)) {
    Place *target = PLACE_OF(player, place);
    if ((int32_t)((target->state >> (flag & 31)) & 1) != on) {
        CALL(Place_SetFlag, player, place, flag, on);
        CALL(Event_Post, EVENT_OF(player, EVENT_SET_PLACE_FLAG), place, flag, on);
    }
}

/* posts an event: card words among the arguments get their kind worked out, then it goes on the list and into the replay */
GAME_FN(0x5b9170, CDECLCALL, void, Event_Post, (uint32_t number, uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint16_t rec[4];
    uint16_t event_number, event_arg1, event_arg2, event_arg3;
    uint32_t card, kind, seed;

    /* a running replay doesn't record new events */
    if ((GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 0x180) == 0x80)
        return;

    event_number = (uint16_t)number;
    event_arg1 = (uint16_t)arg1;
    event_arg2 = (uint16_t)arg2;
    event_arg3 = (uint16_t)arg3;

    switch (number & 0xfff) {
    case EVENT_SHUFFLE_DECK:
        seed = CALL(Rand_Next);
        event_arg1 = (uint16_t)seed;
        event_arg2 = (uint16_t)(seed >> 16);
        break;
    /* the first argument is a card word: replace its id with the kind of card */
    case EVENT_DECK_TO_HAND: case EVENT_REMOVE_FROM_DECK: case EVENT_DECK_TO_PLACE: case EVENT_DECK_TO_GRAVE:
    case EVENT_DECK_TO_BANISHED: case EVENT_ADD_ON_DECK: case EVENT_ADD_UNDER_DECK:
    case EVENT_ADD_TO_GRAVE: case EVENT_ADD_TO_BANISHED:
    case EVENT_REMOVE_FROM_HAND: case EVENT_ADD_TO_HAND:
    case EVENT_GRAVE_TO_HAND: case EVENT_REMOVE_FROM_GRAVE: case EVENT_GRAVE_TO_BANISHED:
    case EVENT_PUT_IN_GRAVE: case EVENT_REMOVE_FROM_FUSION: case EVENT_FUSION_TO_GRAVE:
    case EVENT_BANISHED_TO_GRAVE:
        card = ((arg2 & 0xffff) << 16) | (arg1 & 0xffff);
        kind = CALL(Card_Kind, card & 0xfff);
        card = (kind & 0xfff) | (card & 0xfffff000);
        event_arg1 = (uint16_t)card;
        event_arg2 = (uint16_t)(card >> 16);
        break;
    /* the same, with the card word in the second argument */
    case EVENT_SPECIAL_SUMMON_CARD: case EVENT_PUT_MONSTER: case EVENT_PUT_SPECIAL_SUMMON: case EVENT_SET_CARD:
    case 0xaa:
        card = ((arg3 & 0xffff) << 16) | (arg2 & 0xffff);
        kind = CALL(Card_Kind, card & 0xfff);
        card = (kind & 0xfff) | (card & 0xfffff000);
        event_arg2 = (uint16_t)card;
        event_arg3 = (uint16_t)(card >> 16);
        break;
    }

    if (Event_Count < 0x100) {
        GAME_VAR(uint16_t, ADDR(Event_List) + (GAME_VAR(uint32_t, ADDR(Event_Count)) & 0xffff) * 8) = event_number;
        GAME_VAR(uint16_t, ADDR(Event_ListArg1) + (GAME_VAR(uint32_t, ADDR(Event_Count)) & 0xffff) * 8) = event_arg1;
        GAME_VAR(uint16_t, ADDR(Event_ListArg2) + (GAME_VAR(uint32_t, ADDR(Event_Count)) & 0xffff) * 8) = event_arg2;
        GAME_VAR(uint16_t, ADDR(Event_ListArg3) + (GAME_VAR(uint32_t, ADDR(Event_Count)) & 0xffff) * 8) = event_arg3;
        Event_Count = Event_Count + 1;
    }

    rec[3] = event_arg3;
    rec[2] = event_arg2;
    rec[0] = event_number;
    rec[1] = event_arg1;
    CALL(Replay_AddEvent, rec);
}

/* puts an event on the list as it is, without working out card kinds */
GAME_FN(0x5b9370, CDECLCALL, void, Event_Append, (uint32_t word, uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint16_t count = EVENTS.count;
    if (count < 0x100) {
        uint16_t *slot = (uint16_t *)&EVENTS.waiting[count];
        slot[0] = (uint16_t)word;
        slot[1] = (uint16_t)arg1;
        slot[2] = (uint16_t)arg2;
        slot[3] = (uint16_t)arg3;
        EVENTS.count = count + 1;
    }
}

/* an event that came from the other computer: keep it and let the replay record it */
GAME_FN(0x5b93f0, CDECLCALL, uint32_t, Event_Receive, (uint32_t number, uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint16_t event[4];
    uint32_t pending;

    /* the word covers the event step and the cost step next to it, only the event step is cleared */
    GAME_VAR(uint16_t, ADDR(Net_EventStep)) &= 0xff00u;

    pending = NET.pending;
    Net_Event = (uint16_t)number;
    event[0] = (uint16_t)number;
    pending |= 0x80u;
    Net_EventArg1 = (uint16_t)arg1;
    Net_EventArg2 = (uint16_t)arg2;
    Net_EventArg3 = (uint16_t)arg3;
    NET.pending = pending;
    event[1] = (uint16_t)arg1;
    event[2] = (uint16_t)arg2;
    event[3] = (uint16_t)arg3;
    return CALL(Replay_AddEvent, event);
}

/* the original jumps to most handlers instead of calling them */
static uint32_t jump_to_handler(uint32_t fn) { guest_shift(4); return CALL_CDECL(fn); }

GAME_FN(0x5b9470, CDECLCALL, uint32_t, Event_RunHandler, (void)) {
    uint32_t event = Event_Current & 0xfff;
    Cursor_WasMoved &= 0xfffe;
    switch (event) {
    case 0x1: return jump_to_handler(AT_Command_ReadyCards);
    case 0x2: return jump_to_handler(AT_Command_ClearTurnFlags);
    case 0x3: return jump_to_handler(AT_Command_NextTurn);
    case 0x4: return jump_to_handler(AT_Command_EndDuel);
    case 0x5: return jump_to_handler(AT_Command_ShowExodia);
    case 0x6: return jump_to_handler(AT_Command_ShowDestinyBoard);
    case 0x7: return jump_to_handler(AT_Command_PlayReaction);
    case 0x8: return jump_to_handler(AT_Command_FlashCard);
    case 0xa: return jump_to_handler(AT_Command_AddChainMark);
    case 0xb: return jump_to_handler(AT_Command_ResolveChainMark);
    case 0xc: return jump_to_handler(AT_Command_ChangeDuelFlag);
    case 0xd: return jump_to_handler(AT_Command_ChangePlayerFlag);
    case 0xe: return jump_to_handler(AT_Command_ChangePlaceFlag);
    case 0x11: return jump_to_handler(AT_Command_SetTerrain);
    case 0x12: case 0x13: case 0x41: case 0x74: case 0xa1: case 0xfa: return jump_to_handler(AT_Command_Skip);
    case 0x14: return jump_to_handler(AT_Command_StartDuel);
    case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1a: case 0x1b: return jump_to_handler(AT_Command_SetDuelFlag);
    case 0x1e: return jump_to_handler(AT_Command_ShowCardEffect);
    case 0x1f: return jump_to_handler(AT_Command_PointAtHandCard);
    case 0x20: return jump_to_handler(AT_Command_ShuffleCardPile);
    case 0x21: return jump_to_handler(AT_Command_PickRandomHandCard);
    case 0x30: return jump_to_handler(AT_Command_CalcBattle);
    case 0x31: return jump_to_handler(AT_Command_ShowBattleDamage);
    case 0x32: return jump_to_handler(AT_Command_StartBattle);
    case 0x33: return jump_to_handler(AT_Command_DeclareAttack);
    case 0x34: return jump_to_handler(AT_Command_DeclareDirectAttack);
    case 0x35: return jump_to_handler(AT_Command_MarkAttacked);
    case 0x37: return jump_to_handler(AT_Command_EndBattle);
    case 0x38: return jump_to_handler(AT_Command_StartDamage);
    case 0x39: return jump_to_handler(AT_Command_FlipEffects);
    case 0x3a: return jump_to_handler(AT_Command_SetBattleFlag);
    case 0x3b: return jump_to_handler(AT_Command_NextAttack);
    case 0x3c: return jump_to_handler(AT_Command_TakeAttacker);
    case 0x40: return jump_to_handler(AT_Command_ZeroLife);
    case 0x42: return CALL(Command_ChangeLife, 1);
    case 0x43: return CALL(Command_ChangeLife, 0);
    case 0x4d: return jump_to_handler(AT_Command_SetLink);
    case 0x50: return CALL(Command_ShowPhase, 0);
    case 0x51: return CALL(Command_ShowPhase, 1);
    case 0x52: return CALL(Command_ShowPhase, 2);
    case 0x53: return CALL(Command_ShowPhase, 3);
    case 0x54: return CALL(Command_ShowPhase, 4);
    case 0x55: return CALL(Command_ShowPhase, 5);
    case 0x56: return jump_to_handler(AT_Command_ClearAttackDisplay);
    case 0x57: return jump_to_handler(AT_Command_AddPlaceMark);
    case 0x58: return jump_to_handler(AT_Command_ShowPlaceMark);
    case 0x59: return jump_to_handler(AT_Command_ShowFusionMark);
    case 0x5a: return jump_to_handler(AT_Command_UpdatePlaceMark);
    case 0x60: return jump_to_handler(AT_Command_ShuffleDeck);
    case 0x61: return jump_to_handler(AT_Command_Draw);
    case 0x62: return jump_to_handler(AT_Command_DiscardDeck);
    case 0x63: return jump_to_handler(AT_Command_BanishDeck);
    case 0x64: return jump_to_handler(AT_Command_DeckToHand);
    case 0x65: return jump_to_handler(AT_Command_RemoveFromDeck);
    case 0x66: return jump_to_handler(AT_Command_DeckToPlace);
    case 0x67: return jump_to_handler(AT_Command_DeckToGrave);
    case 0x68: return jump_to_handler(AT_Command_DeckToBanished);
    case 0x6a: return jump_to_handler(AT_Command_AddOnDeck);
    case 0x6b: return jump_to_handler(AT_Command_AddUnderDeck);
    case 0x6c: return jump_to_handler(AT_Command_BringToDeckTop);
    case 0x6e: case 0x75: case 0x76: return jump_to_handler(AT_Command_ShowCardInfo);
    case 0x6f: return jump_to_handler(AT_Command_ShowSummonEffect);
    case 0x70: return jump_to_handler(AT_Command_SpecialSummonBySerial);
    case 0x71: return jump_to_handler(AT_Command_SummonFromHand);
    case 0x72: return jump_to_handler(AT_Command_ShowActivation);
    case 0x73: return jump_to_handler(AT_Command_ShowPlayedCard);
    case 0x77: return jump_to_handler(AT_Command_PutToken);
    case 0x78: return jump_to_handler(AT_Command_ClearPlace);
    case 0x79: return jump_to_handler(AT_Command_DestroyCard);
    case 0x7a: return jump_to_handler(AT_Command_BlowUpCard);
    case 0x7b: return jump_to_handler(AT_Command_PlaceToBanished);
    case 0x7c: return jump_to_handler(AT_Command_DestroyFighter);
    case 0x7d: return jump_to_handler(AT_Command_AddToGrave);
    case 0x7e: return jump_to_handler(AT_Command_AddToBanished);
    case 0x7f: return jump_to_handler(AT_Command_FlipCard);
    case 0x80: return jump_to_handler(AT_Command_ChangePosition);
    case 0x81: return jump_to_handler(AT_Command_PlaceToHand);
    case 0x82: return jump_to_handler(AT_Command_PlaceToDeck);
    case 0x83: return jump_to_handler(AT_Command_MoveToPlace);
    case 0x84: return jump_to_handler(AT_Command_ShowCardList);
    case 0x85: return jump_to_handler(AT_Command_SwapPlaces);
    case 0x86: return jump_to_handler(AT_Command_AddLink);
    case 0x87: return jump_to_handler(AT_Command_RemoveLinks);
    case 0x88: return jump_to_handler(AT_Command_SetValue);
    case 0x8a: return jump_to_handler(AT_Command_SetCounter);
    case 0x8b: return jump_to_handler(AT_Command_AddCardCounter);
    case 0x8d: case 0xa2: return jump_to_handler(AT_Command_ClearLinks);
    case 0x8e: return jump_to_handler(AT_Command_MoveCard);
    case 0x8f: return jump_to_handler(AT_Command_TransferCard);
    case 0x90: return jump_to_handler(AT_Command_PutOnField);
    case 0x91: return jump_to_handler(AT_Command_ActivateOnField);
    case 0x92: return jump_to_handler(AT_Command_MarkSummoned);
    case 0x94: return jump_to_handler(AT_Command_SetEffectReady);
    case 0x95: return jump_to_handler(AT_Command_MoveAcrossField);
    case 0x97: return jump_to_handler(AT_Command_SetCardStage);
    case 0xa5: return jump_to_handler(AT_Command_SpecialSummon);
    case 0xa6: return jump_to_handler(AT_Command_SetCard);
    case 0xa7: return jump_to_handler(AT_Command_PlaceToGrave);
    case 0xad: return jump_to_handler(AT_Command_ReactToCardChange);
    case 0xae: return jump_to_handler(AT_Command_ShuffleFlaggedPlaces);
    case 0xb0: return jump_to_handler(AT_Command_NegateLastChainLink);
    case 0xb1: return jump_to_handler(AT_Command_DisableCard);
    case 0xb2: return jump_to_handler(AT_Command_LinkCard);
    case 0xb5: return jump_to_handler(AT_Command_MovePlaceCard);
    case 0xc0: return jump_to_handler(AT_Command_HandToGrave);
    case 0xc1: return jump_to_handler(AT_Command_HandToBanished);
    case 0xc2: return jump_to_handler(AT_Command_RemoveFromHand);
    case 0xc3: return jump_to_handler(AT_Command_HandToDeck);
    case 0xc4: return jump_to_handler(AT_Command_NormalSummonPacked);
    case 0xc5: return jump_to_handler(AT_Command_PlaySpellPacked);
    case 0xc6: return jump_to_handler(AT_Command_ShuffleHand);
    case 0xc7: return jump_to_handler(AT_Command_SwapHandCards);
    case 0xcb: return jump_to_handler(AT_Command_AddToHand);
    case 0xcc: return jump_to_handler(AT_Command_HandMaterialToGrave);
    case 0xcd: return jump_to_handler(AT_Command_HandMaterialToBanished);
    case 0xce: return jump_to_handler(AT_Command_NormalSummon);
    case 0xcf: return jump_to_handler(AT_Command_PlaySpell);
    case 0xd0: return jump_to_handler(AT_Command_GraveToDeckTop);
    case 0xd1: return jump_to_handler(AT_Command_GraveToDeckBottom);
    case 0xd2: return jump_to_handler(AT_Command_GraveToHand);
    case 0xd3: return jump_to_handler(AT_Command_RemoveFromGrave);
    case 0xd4: return jump_to_handler(AT_Command_GraveToBanished);
    case 0xd6: return jump_to_handler(AT_Command_GraveIntoDeck);
    case 0xd7: return jump_to_handler(AT_Command_PutInGrave);
    case 0xd8: return jump_to_handler(AT_Command_GraveCardToSpell);
    case 0xdc: return jump_to_handler(AT_Command_RemoveFromFusion);
    case 0xdd: return jump_to_handler(AT_Command_FusionToGrave);
    case 0xde: return jump_to_handler(AT_Command_BanishedToGrave);
    case 0xdf: return jump_to_handler(AT_Command_ShowGraveCard);
    case 0xe0: return jump_to_handler(AT_Command_TossCoin);
    case 0xe1: return jump_to_handler(AT_Command_TossThreeCoins);
    case 0xe2: case 0xe3: return jump_to_handler(0x40a690);
    case 0xe4: return jump_to_handler(AT_Command_RollDice);
    case 0xe5: return jump_to_handler(AT_Command_ShowSpiritLetter);
    case 0xe6: return jump_to_handler(AT_Command_ReactToCardResult);
    case 0xe8: return jump_to_handler(AT_Command_StoreCardIds);
    case 0xe9: return jump_to_handler(AT_Command_ShowThreeCards);
    case 0xea: return jump_to_handler(AT_Command_ClearBattleDisplay);
    case 0xeb: return jump_to_handler(AT_Command_TutorialBustUp);
    case 0xec: return jump_to_handler(AT_Command_ClearTutorialBustUp);
    case 0xed: return jump_to_handler(AT_Command_TutorialText);
    case 0xee: return jump_to_handler(AT_Command_ClearTutorialText);
    case 0xef: return jump_to_handler(AT_Command_TutorialFrame);
    case 0xf0: return jump_to_handler(AT_Command_ClearTutorialFrame);
    case 0xf1: return jump_to_handler(AT_Command_Wait);
    case 0xf2: return jump_to_handler(AT_Command_SetTutorialTarget);
    case 0xf3: return jump_to_handler(AT_Command_WaitForCursor);
    case 0xf4: return jump_to_handler(AT_Command_SetUpCard);
    case 0xf5: return jump_to_handler(AT_Command_ShowDialog);
    case 0xf6: return jump_to_handler(AT_Command_PointAttack);
    case 0xf7: return jump_to_handler(AT_Command_TutorialTimer);
    case 0xf8: return jump_to_handler(AT_Command_JumpIfAnswer);
    case 0xf9: return jump_to_handler(AT_Command_JumpToLabel);
    case 0xfb: return jump_to_handler(AT_Command_OpenSelection);
    case 0xfc: return jump_to_handler(AT_Command_AnswerFromSelection);
    case 0xff: return jump_to_handler(AT_Command_SetCardId);
    case 0x100: return jump_to_handler(AT_Command_LockTutorialInput);
    }
    return Command_State &= ~0x4000u;
}

/* carries out the event the other computer sent, one step per call, and tells it when a step is done */
GAME_FN(0x5b9bf0, CDECLCALL, uint32_t, Event_RunReceived, (void)) {
    uint32_t state = Net_EventStep & 0xff;
    if (state == 0) {
        CALL(MemCopy, ADDR(Event_Current), ADDR(Net_Event), 8);
        uint32_t flags = Command_State;
        uint32_t step = Net_EventStep;
        flags = (flags & 0xffffff80) | 0x4000;
        Command_State = flags;
        uint32_t low = Net_EventStep & 0xff;
        step += 1;
        step = (step & 0xffffff00) | ((step & 0xff) ^ low);
        step &= 0xff;
        Net_EventStep ^= step;
    } else if (state != 1) {
        if (state == 2)
            goto fire;
        return 1;
    }
    CALL(Event_RunHandler);
    if ((Command_State & 0x4000) != 0)
        return 1;
    {
        uint32_t step = Net_EventStep;
        uint32_t low = Net_EventStep & 0xff;
        step += 1;
        step = (step & 0xffffff00) | ((step & 0xff) ^ low);
        step &= 0xff;
        Net_EventStep ^= step;
    }
fire:
    CALL(Net_SendWords, NET_EVENT_DONE, 0, 0, 0);
    Pending_Questions &= 0xffffff7f;
    return 1;
}

/* carries out the next event of the list, one step per call; over the network the ones the other
 * computer sent are run first */
GAME_FN(0x5b9ca0, CDECLCALL, uint32_t, Event_RunNext, (void)) {
    uint16_t menu;
    uint32_t state;

    if (DUEL.phase.over_net && NET.event_came) {
        guest_shift(4);   /* a jmp */
        return CALL(Event_RunReceived);
    }

    menu = Menu_Serial;
    state = (uint32_t)menu >> 8;
    if (state == 0) {
        if (Event_Count == 0)
            return 0;
        guest_shift(-4);
        CALL(MemCopy, ADDR(Event_Current), ADDR(Event_List), 8);
        Event_Count = (uint16_t)(Event_Count - 1);
        if (Event_Count != 0) {
            uint32_t from = ADDR(Event_List);
            int i = 0;
            guest_shift(-4);
            do {
                CALL(MemCopy, from, from + 8, 8);
                i++;
                from += 8;
            } while (i < (int32_t)(GAME_VAR(uint32_t, ADDR(Event_Count)) & 0xffff));
            guest_shift(4);
        }
        guest_shift(4);
        Pending_Questions |= 0x100;         /* NET.event_done */
        Command_State |= 0x4000;            /* EVENTS.is_busy */
        if (Duel_Phase & 0x10) {            /* DUEL.phase.over_net */
            CALL(Net_Send, NET_EVENT, ADDR(Event_Current), 8);
            Pending_Questions &= 0xfffffeff;
        }
        Command_State &= 0xffffc000;        /* step and counter back to 0 */
        Menu_Serial = (uint16_t)(((Menu_Serial & 0xff00) + 0x100) ^ (Menu_Serial & 0xff));
        menu = Menu_Serial;
        state = 1;
    } else if (state != 1) {
        if (state != 2)
            return 0;
    }

    if (state != 2) {
        CALL(Event_RunHandler);
        if (Command_State & 0x4000)
            return 1;
        Menu_Serial = (uint16_t)(((Menu_Serial & 0xff00) + 0x100) ^ (Menu_Serial & 0xff));
        menu = Menu_Serial;
    }

    if ((Pending_Questions & 0x100) == 0)
        return 1;
    Menu_Serial = (uint16_t)(menu & 0xff);
    if (Event_Count != 0)
        return 1;
    if ((GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 0x180) != 0x80)     /* not a replay */
        return 0;
    if (Command_State & 0x4000)
        return 0;
    CALL(Event_ReadReplay, 0);
    return 1;
}

/* appends events from the replay to the list, one of them or all that are left */
GAME_FN(0x5bc580, CDECLCALL, void, Event_ReadReplay, (uint32_t all)) {
    if (!CALL(Replay_AtEnd)) {
        do {
            uint8_t *event = (uint8_t *)CALL(Replay_GetEvent);
            uint16_t number = FIELD(uint16_t, event, 0);
            uint16_t arg1 = FIELD(uint16_t, event, 2);
            uint16_t arg2 = FIELD(uint16_t, event, 4);
            uint16_t arg3 = FIELD(uint16_t, event, 6);
            CALL(Event_Append, number, arg1, arg2, arg3);
            CALL(Replay_Advance);
            if (all == 0)
                return;
        } while (!CALL(Replay_AtEnd));
    }
    Duel_SeatsHigh |= 2;
}
