/* Carrying out events that move cards and set flags */
#include "../cards.h"

/* Nobody has attacked yet, works out who can. */
GAME_FN(0x570cf0, CDECLCALL, uint32_t, Command_StartBattle, (void))
{
    uint32_t player = EVENTS.current.player;
    if ((GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 0x180) == 0x80)
        CALL(AttackDisplay_Begin, player);
    for (uint32_t place = 0; place < 5; place++) {
        Place *spot = PLACE_OF(player, place);
        if ((uint16_t)CALL(Card_Kind, spot->card.id) == KIND_CHTHONIAN_EMPEROR_DRAGON)
            GAME_VAR(uint8_t, ADDR(Place_FlagsHigh) + (player & 1) * SIDE + place * 0x90) |= 2;    /* the ready bit */
    }
    PLAYER_OF(player)->has_attacked = 0;
    CALL(Player_UpdateAttackers, ADDR(Player_LifePoints), player, 0, 1);
    return Command_State &= ~0x4000u;
}

GAME_FN(0x570da0, CDECLCALL, void, Command_MarkAttacked, (void)) {
    uint32_t player = PLAYER;
    CALL(Monster_MarkAttacked, player, Event_Arg1);
    END_COMMAND();
}

GAME_FN(0x570dd0, CDECLCALL, uint32_t, Command_CalcBattle, (void))
{
    CALL(Battle_CalcStats, 0);
    CALL(Battle_CalcResult, 0);
    return END_COMMAND();
}

GAME_FN(0x570df0, CDECLCALL, uint32_t, Command_EndBattle, (void))
{
    uint32_t card = Event_Arg1;
    uint8_t turn = Duel_Phase;
    if (!(turn & 0x10) || !((Duel_Seats ^ turn) & 1)) { Player_Attackers = 0; Player1_Attackers = 0; if (card) { uint32_t id = CALL(Card_FromKind, 0x246); CALL(Place_RemoveMarksFrom, 0xb00 | (Duel_Phase & 1), id, 1); } Duel_PhaseStep &= 0xff00; GAME_VAR(uint16_t, ADDR(Duel_Phase)) = Duel_Phase | 0xc00; }
    Duel_Flags &= ~3u;
    return Command_State &= ~0x4000u;
}

GAME_FN(0x570e90, CDECLCALL, uint32_t, Command_StartDamage, (void))
{
    uint8_t arg = (uint8_t)Event_Arg1;
    DUEL.phase.battle_step = BATTLE_STEP_FLIP_TARGET;
    DUEL.battle_substep = ~arg & 1;
    DUEL.flags |= 1;
    return END_COMMAND();
}

GAME_FN(0x570ee0, CDECLCALL, uint32_t, Command_FlipEffects, (void))
{
    CALL(Battle_CalcStats, 0);
    Duel_PhaseStep &= 0xff00;
    GAME_VAR(uint16_t, ADDR(Duel_Phase)) = Duel_Phase | 0x900;
    return Command_State &= ~0x4000u;
}

GAME_FN(0x570f20, CDECLCALL, uint32_t, Command_SetBattleFlag, (void))
{
    GAME_VAR(uint8_t, ADDR(Battle_State)) |= 0x20;
    return END_COMMAND();
}

/* Counts the attack as done and moves on to the next attacker. Over the net, the player whose turn it isn't leaves the step alone */
GAME_FN(0x570f40, CDECLCALL, uint32_t, Command_NextAttack, (void))
{
    uint32_t player = PLAYER;
    uint16_t place = Event_Arg1;
    uint8_t turn = Duel_Phase;
    if (!(turn & 0x10) || !((Duel_Seats ^ turn) & 1)) {
        GAME_VAR(uint8_t, ADDR(Duel_PhaseStep)) = 0;
        GAME_VAR(uint16_t, ADDR(Duel_Phase)) = turn | BATTLE_STEP_NEXT << 8;
    }
    CALL(Monster_MarkAttacked, player, place);
    Duel_Flags &= ~2u;
    return END_COMMAND();
}

GAME_FN(0x570fb0, CDECLCALL, uint32_t, Command_ClearPlace, (void))
{
    uint32_t player = PLAYER;
    PLACE_OF(player, Event_Arg1)->card.word &= 0xfffff000u;
    return END_COMMAND();
}

GAME_FN(0x571010, CDECLCALL, uint32_t, Command_AddToGrave, (void))
{
    uint32_t card = card_arg(1);
    if (card & 0xfff)
        CALL(Grave_AddCard, &card);
    return END_COMMAND();
}

GAME_FN(0x571080, CDECLCALL, uint32_t, Command_AddToBanished, (void))
{
    uint32_t card = card_arg(1);
    if (card & 0xfff)
        CALL(Banished_AddCard, &card, 0);
    return END_COMMAND();
}

/* A card on the table is banished. */
GAME_FN(0x5710f0, CDECLCALL, uint32_t, Command_PlaceToBanished, (void))
{
    uint32_t player = PLAYER, place = ARG(1), kind = ARG(2), step = STEP;
    if (step > 1) return step - 1;
    if (step) {
        uint32_t busy = CALL(DuelField_IsBusy);
        return busy ? busy : END_COMMAND();
    }
    Place *spot = PLACE_OF(player, place);
    if (!spot->card.id) return END_COMMAND();
    if (kind == KIND_LEFT_LEG_OF_THE_FORBIDDEN_ONE) {
        uint32_t *data = (uint32_t *)CALL(Card_At, player, place, 0);
        *data = (*data & ~0x80000u) | 0x100000;
    }
    if (kind == KIND_RIGHT_ARM_OF_THE_FORBIDDEN_ONE) {
        uint32_t *data = (uint32_t *)CALL(Card_At, player, place, 0);
        *data = (*data & ~0x100000u) | 0x80000;
    }
    CALL(Card_Copy, &MOVING, spot);
    CALL(Place_MoveToBanished, player, place);
    show_move(MOVING, (place & 0xff) << 6 | player, (MOVING >> 12 & 1) | 0x805e);
    return NEXT_STEP();
}

/* a card on the table goes to its owner's hand (or fusion pile) */
GAME_FN(0x571250, CDECLCALL, uint32_t, Command_PlaceToHand, (void))
{
    uint32_t player = PLAYER, place = ARG(1);
    uint8_t *card = PLACE(player, place);
    if (STEP == 0) return ID(card) ? NEXT_STEP() : END_COMMAND();
    if (STEP > 1) { CALL(Place_MoveToHand, player, place); return END_COMMAND(); }
    CALL(Card_Copy, &MOVING, card);
    CALL(Place_ForgetHistory, player, place);
    /* the token kinds don't get a flight animation */
    if (KIND(MOVING & 0xfff) < 0x780 || KIND(MOVING & 0xfff) > 0x783) {
        uint16_t from = (card[6] << 8 | (place & 0xff)) << 6 | player;
        uint32_t owner = MOVING >> 12 & 1;
        uint32_t pile = CALL(Card_IsFusion, MOVING & 0xfff) ? PLACE_FUSION : PLACE_HAND;
        uint32_t index = CALL(Card_IsFusion, MOVING & 0xfff) ? 1 : COUNT(owner, 4);
        show_move(MOVING, from, PILE_SPOT(owner, pile, index));
    }
    return NEXT_STEP();
}

/* a card on the table goes to its owner's deck (or fusion pile) */
GAME_FN(0x571490, CDECLCALL, uint32_t, Command_PlaceToDeck, (void))
{
    uint32_t player = PLAYER, place = ARG(1);
    uint8_t *card = PLACE(player, place);
    if (STEP == 0) return ID(card) ? NEXT_STEP() : END_COMMAND();
    if (STEP > 1) { CALL(Place_ForgetHistory, player, place); CALL(Place_MoveToDeck, player, place); return END_COMMAND(); }
    CALL(Card_Copy, &MOVING, card);
    /* the token kinds don't get a flight animation */
    if (KIND(MOVING & 0xfff) < 0x780 || KIND(MOVING & 0xfff) > 0x783) {
        uint16_t from = (card[6] << 8 | (place & 0xff)) << 6 | player;
        uint32_t owner = MOVING >> 12 & 1;
        uint32_t pile = CALL(Card_IsFusion, MOVING & 0xfff) ? PLACE_FUSION : PLACE_DECK;
        show_move(MOVING, from, SPOT(owner, pile, CALL(Card_IsFusion, MOVING & 0xfff) != 0));
    }
    return NEXT_STEP();
}

/* a card on the table moves to another place, possibly of the other player */
GAME_FN(0x571670, CDECLCALL, uint32_t, Command_MoveToPlace, (void))
{
    uint32_t player = ARG(1) & 0xff, from_place = ARG(1) >> 8;
    uint32_t to_player = ARG(2) & 0xff, to_place = ARG(2) >> 8, step = STEP;
    uint8_t *old_place = PLACE(player, from_place), *new_place = PLACE(to_player, to_place);
    if (step == 0) {
        if (from_place > PLACE_FIELD || to_place > PLACE_FIELD) END_COMMAND();
        else NEXT_STEP();
        return player;
    }
    if (step == 1) {
        CALL(Card_Copy, &MOVING, CALL(Card_At, player, from_place, 0));
        uint16_t from = FIELD(uint16_t, old_place, 6) << 14 | (from_place & 0x1f) << 1 | (player & 1);
        uint16_t there = (from & 0xc000) | (to_place & 0x1f) << 1 | (to_player & 1);
        if (to_place >= PLACE_SPELL) there &= 0xbfff;
        show_move(MOVING, from, there);
        return NEXT_STEP();
    }
    CALL(MemCopy, new_place, old_place, 0x90);
    CALL(Card_Copy, new_place, &MOVING);
    CALL(MemZero, old_place, 0x90);
    Place_Leaving &= ~(1u << (player * 16 + from_place & 31));
    FIELD(uint32_t, new_place, 0x8c) &= ~0x20000u;
    if (to_place >= PLACE_SPELL) FIELD(uint16_t, new_place, 6) &= ~1;
    CALL(Field_RepointLinks, from_place << 8 | player, to_place << 8 | to_player);
    return END_COMMAND();
}

/* two cards on the table change places */
GAME_FN(0x5718c0, CDECLCALL, uint32_t, Command_SwapPlaces, (void))
{
    uint32_t player = ARG(1) & 0xff, place = ARG(1) >> 8;
    uint32_t player2 = ARG(2) & 0xff, place2 = ARG(2) >> 8;
    Place *a = PLACE_OF(player, place), *b = PLACE_OF(player2, place2);
    uint8_t keep[0x90];
    switch (STEP) {
    case 0:
        if (!a->card.id || !b->card.id) return END_COMMAND();
        CALL(MemCopy, keep, b, 0x90);
        CALL(MemCopy, b, a, 0x90);
        CALL(MemCopy, a, keep, 0x90);
        a->state &= ~(1u << PLACE_FLAG_POSITION_LOCKED);
        b->state &= ~(1u << PLACE_FLAG_POSITION_LOCKED);
        /* both places stay empty while the cards fly: their ids wait in the command */
        uint32_t at = place << 8 | player, at2 = place2 << 8 | player2, spare = place2 << 8 | ((player2 + 2) & 0xff);
        CALL(Field_RepointLinks, at, spare);
        CALL(Field_RepointLinks, at2, at);
        CALL(Field_RepointLinks, spare, at2);
        MOVING = (MOVING & ~0xfffu) | b->card.id;
        ARG(3) = a->card.id;
        a->card.word &= ~0xfffu;
        b->card.word &= ~0xfffu;
        return NEXT_STEP();
    case 1: {
        uint16_t from = (FIELD(uint8_t, a, 6) << 8 | place) << 6 | (player & 1);
        uint16_t to = (FIELD(uint8_t, b, 6) << 8 | place2) << 6 | (player2 & 1);
        CALL(CardAnim_Swap, &from, &to);
        return NEXT_STEP();
    }
    case 2:
        a->card.word = (a->card.word & ~0xfffu) | (ARG(3) & 0xfff);
        b->card.word = (b->card.word & ~0xfffu) | (MOVING & 0xfff);
    }
    return END_COMMAND();
}

/* the place to link (low half of Event_Arg2), where the link comes from, and the link itself */
GAME_FN(0x571bc0, CDECLCALL, uint32_t, Command_AddLink, (void))
{
    CALL(Place_AddLink, GAME_VAR(uint16_t, ADDR(Event_Arg2)), Event_Arg1, Event_Arg3);
    return END_COMMAND();
}

/* the place and the player (top bit of Event_Current), the link's index (high half of Event_Arg1) and the link */
GAME_FN(0x571bf0, CDECLCALL, uint32_t, Command_SetLink, (void))
{
    uint32_t place = Event_Arg1;
    CALL(Place_SetLink, (place & 0xff) << 8 | GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15, place >> 8,
         GAME_VAR(uint16_t, ADDR(Event_Arg2)), Event_Arg3);
    return END_COMMAND();
}

GAME_FN(0x571c40, CDECLCALL, uint32_t, Command_RemoveLinks, (void))
{
    uint32_t args = ARG(3);
    uint32_t kind = args & 0xff;
    CALL_CDECL(kind == LINK_MARK || kind - 1 > 7 ? AT_Place_RemoveMarksFrom : AT_Place_RemoveLinksFrom, ARG(2), ARG(1), args >> 8 == 0);
    return END_COMMAND();
}

/* adds to a place's value, or sets it from zero when arg 3 is set */
GAME_FN(0x571cd0, CDECLCALL, uint32_t, Command_SetValue, (void))
{
    uint32_t place = GAME_VAR(uint8_t, ADDR(Event_Arg1));
    uint16_t *value = &PLACE_OF(PLAYER, place)->value;
    *value = (ARG(3) ? *value : 0) + ARG(2);
    return END_COMMAND();
}

/* puts a number of turn marks on the card in the place */
GAME_FN(0x571d70, CDECLCALL, uint32_t, Command_SetCounter, (void))
{
    Place *place = PLACE_OF(PLAYER, ARG(1));
    if (place->card.id) place->turns = GAME_VAR(uint8_t, ADDR(Event_Arg2));
    return END_COMMAND();
}

GAME_FN(0x571de0, CDECLCALL, uint32_t, Command_ClearLinks, (void))
{
    PLACE_OF(PLAYER, ARG(1))->link_count = 0;
    return END_COMMAND();
}

/* draws arg 2 cards one by one, back to step 1 until the count runs out */
GAME_FN(0x571e30, CDECLCALL, uint32_t, Command_Draw, (void))
{
    uint32_t player = PLAYER, step = STEP;
    if (step == 0) {
        NEXT_STEP();
        Player *self = PLAYER_OF(player);
        if (!self->deck_count) {
            self->decked_out = 1;
            END_COMMAND();
        }
        return player * SIDE;
    }
    if (step == 1) {
        CALL(Card_Copy, &MOVING, &PLAYER_OF(player)->deck[0]);
        CALL(Deck_DrawToHand, player, ARG(1));
        show_move(MOVING, player | PLACE_DECK << 1, PILE_SPOT(player, PLACE_HAND, COUNT(player, 4) - 1));
        return NEXT_STEP();
    }
    if (step == 2 && --ARG(2)) {
        uint32_t state = STATE;
        return (GO_TO_STEP(state - 1) ^ state) & 0x7f;
    }
    END_COMMAND();
    return step - 2;
}

/* sends the top of the deck to the graveyard or, with arg 2 set, to the banished cards */
GAME_FN(0x571fc0, CDECLCALL, uint32_t, Command_DiscardDeck, (void))
{
    uint32_t player = PLAYER, count = ARG(1), away = ARG(2), mark = ARG(3), step = STEP;
    if (step == 0) {
        STATE = (STATE & ~0x3f80u) | (count & 0x7f) << 7;
        return STATE & 0x3f80 ? NEXT_STEP() : END_COMMAND();
    }
    if (step == 1) {
        if (!CALL(Deck_TakeAt, player, 0, &MOVING)) return END_COMMAND();
        if (mark) MOVING |= 0x400000;
        show_move(MOVING, player | 0x801a, ((away ? PLACE_BANISHED : PLACE_GRAVE) | 0xc020) << 1 | (MOVING >> 12 & 1));
        return NEXT_STEP();
    }
    if (step > 2) {
        END_COMMAND();
        return count;
    }
    if (away) CALL(Banished_AddCard, &MOVING, 0);
    else CALL(Grave_AddCard, &MOVING);
    uint32_t state = STATE;
    STATE = (state & ~0x3f80u) | (((state & ~0x7fu) - 1) & 0x3f80);
    return GO_TO_STEP(STATE & 0x3f80 ? STATE - 1 : STATE + 1);
}

GAME_FN(0x572140, CDECLCALL, uint32_t, Command_BanishDeck, (void))
{
    uint32_t player = PLAYER, step = STEP;
    if (step == 0) {
        STATE = (STATE & ~0x3f80u) | (ARG(1) & 0x7f) << 7;
        return STATE & 0x3f80 ? NEXT_STEP() : END_COMMAND();
    }
    if (step == 1) {
        if (!CALL(Deck_TakeAt, player, 0, &MOVING)) return END_COMMAND();
        show_move(MOVING, player | 0x801a, player | 0x805e);
        return NEXT_STEP();
    }
    if (step > 2) return step - 2;
    uint32_t busy = CALL(DuelField_IsBusy);
    if (busy) return busy;
    CALL(Banished_AddCard, &MOVING, 0);
    uint32_t state = STATE;
    STATE = (state & ~0x3f80u) | (((state & ~0x7fu) - 1) & 0x3f80);
    return STATE & 0x3f80 ? GO_TO_STEP(STATE - 1) : END_COMMAND();
}

GAME_FN(0x572270, CDECLCALL, uint32_t, Command_DeckToHand, (void))
{
    uint32_t card = card_arg(1), player = PLAYER, step = STEP, state = STATE;
    if (step == 0) return (NEXT_STEP() ^ state) & 0x7f;
    if (step > 1) {
        END_COMMAND();
        return card;
    }
    if (!CALL(Deck_RemoveCard, card >> 12 & 1, &card)) return END_COMMAND();
    CALL(Hand_AddCard, player, &card);
    show_move(card, player | PLACE_DECK << 1, PILE_SPOT(player, PLACE_HAND, COUNT(player, 4) - 1));
    return NEXT_STEP();
}

/* takes the card named in the command's arguments out of its owner's deck */
GAME_FN(0x572410, CDECLCALL, uint32_t, Command_RemoveFromDeck, (void))
{
    uint32_t card = Event_Arg2 << 16 | Event_Arg1;
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    CALL(Deck_RemoveCard, player, &card);
    return END_COMMAND();
}

/* a card from the deck is put straight into a monster zone */
GAME_FN(0x572480, CDECLCALL, uint32_t, Command_DeckToPlace, (void))
{
    uint32_t card = card_arg(1), player = PLAYER, step = STEP;
    int zone = ARG(3);
    if (step == 0) { NEXT_STEP(); return 0; }
    if (step > 1) { CALL(Place_PutMonster, player, zone, &MOVING, 0, 1); return END_COMMAND(); }
    if (!CALL(Deck_RemoveCard, player, &card)) return END_COMMAND();
    CALL(Card_Copy, &MOVING, &card);
    int row = zone < 10 ? zone / 5 * 5 : zone;
    show_move(MOVING, player | 0x801a, ((zone % 5 | 0xfe00) << 5 | (row & 0x1f)) << 1 | player);
    return NEXT_STEP();
}

/* a card from the deck goes to the graveyard, or to the banished zone when asked to */
GAME_FN(0x5725f0, CDECLCALL, uint32_t, Command_DeckToGrave, (void))
{
    uint32_t card = card_arg(1), player = PLAYER, away = ARG(3) & 1, step = STEP;
    if (step == 0) { NEXT_STEP(); return 0; }
    if (step == 1) {
        if (!CALL(Deck_RemoveCard, player, &card)) return END_COMMAND();
        CALL(Card_Copy, &MOVING, &card);
        show_move(MOVING, player | 0x801a, ((0xe + away) | 0xc020) << 1 | player);
        return NEXT_STEP();
    }
    uint32_t busy = CALL(DuelField_IsBusy);
    if (busy) return busy;
    if (away) CALL(Banished_AddCard, &MOVING, 0);
    else CALL(Grave_AddCard, &MOVING);
    return END_COMMAND();
}

/* like DeckToGrave, with the flag set that sends the card to the banished zone */
GAME_FN(0x572770, CDECLCALL, uint32_t, Command_DeckToBanished, (void))
{
    Event_Arg3 = 1;
    guest_shift(4);   /* a jmp */
    return CALL(Command_DeckToGrave);
}

/* a card from the fusion pile goes to the graveyard, or to the banished zone when asked to */
GAME_FN(0x572780, CDECLCALL, uint32_t, Command_FusionToGrave, (void))
{
    uint32_t card = card_arg(1), player = PLAYER, away = ARG(3) & 1, step = STEP;
    if (step == 0) { NEXT_STEP(); return 0; }
    if (step == 1) {
        if (!CALL(Fusion_RemoveCard, player, &card)) return END_COMMAND();
        CALL(Card_Copy, &MOVING, &card);
        show_move(MOVING, player | 0x8018, ((0xe + away) | 0xc020) << 1 | player);
        return NEXT_STEP();
    }
    uint32_t busy = CALL(DuelField_IsBusy);
    if (busy) return busy;
    if (away) CALL(Banished_AddCard, &MOVING, 0);
    else CALL(Grave_AddCard, &MOVING);
    return END_COMMAND();
}

/* a card goes on top of its owner's deck */
GAME_FN(0x572900, CDECLCALL, uint32_t, Command_AddOnDeck, (void))
{
    uint32_t card = GAME_VAR(uint16_t, ADDR(Event_Arg2)) << 16 | Event_Arg1;
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    CALL(Deck_AddOnTop, card >> 12 & 1, &card);
    CALL(Command_RefreshDeckTop, player);
    return Command_State &= ~0x4000u;
}

/* a card goes to the bottom of its owner's deck */
GAME_FN(0x572980, CDECLCALL, uint32_t, Command_AddUnderDeck, (void))
{
    uint32_t card = GAME_VAR(uint16_t, ADDR(Event_Arg2)) << 16 | Event_Arg1;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    CALL(Deck_AddAtBottom, card >> 12 & 1, &card);
    return Command_State &= ~0x4000u;
}

/* the card found by key goes from wherever it lies to the top of its owner's deck */
GAME_FN(0x5729e0, CDECLCALL, uint32_t, Command_BringToDeckTop, (void))
{
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15;
    uint32_t zone = Event_Arg1;
    uint32_t at = CALL(Card_FindLocation, GAME_VAR(uint16_t, ADDR(Event_Arg2)));
    if ((at >> 8 & 0xff) == zone) {
        uint32_t card = *(uint32_t *)CALL(Card_At, at & 0xff, zone, at >> 16);
        CALL(Deck_RemoveCard, player, &card);
        CALL(Deck_AddOnTop, player, &card);
        CALL(Command_RefreshDeckTop, player);
    }
    return Command_State &= ~0x4000u;
}

/* a fusion material card is taken out of the fusion pile */
GAME_FN(0x572a70, CDECLCALL, uint32_t, Command_RemoveFromFusion, (void))
{
    uint32_t card = GAME_VAR(uint16_t, ADDR(Event_Arg2)) << 16 | Event_Arg1;
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    CALL(Fusion_RemoveCard, player, &card);
    return Command_State &= ~0x4000u;
}

/* a card from the graveyard goes to its owner's hand, or to the fusion deck if it is a fusion monster */
GAME_FN(0x572ae0, CDECLCALL, uint32_t, Command_GraveToHand, (void))
{
    uint32_t card = card_arg(1);
    uint32_t player = PLAYER;
    uint32_t step = STEP;

    if (step > 1) {
        CALL(Card_ForgetHistory, &card);
        CALL_CDECL((uint16_t)CALL(Card_Frame, MOVING & 0xfff) == 2 ? AT_Fusion_AddCard : AT_Hand_AddCard, player, &card);
        return END_COMMAND();
    }

    if (!step) NEXT_STEP();
    CALL(Grave_RemoveCard, player, &card);
    CALL(Card_Copy, &MOVING, &card);

    uint32_t owner = MOVING >> 12 & 1;
    uint16_t to = PILE_SPOT(owner, PLACE_HAND, PLAYER_OF(player)->hand_count);
    if ((uint16_t)CALL(Card_Frame, MOVING & 0xfff) == 2) to = owner | 0x58;
    show_move(MOVING, player | 0x805c, to);
    return NEXT_STEP();
}

/* the named card goes from the graveyard onto the top of its owner's deck */
GAME_FN(0x572cd0, CDECLCALL, uint32_t, Command_GraveToDeckTop, (void))
{
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15;
    uint32_t kind = CALL(Card_FromKind, Event_Arg1);
    uint32_t step = Command_State & 0x7f;

    if (step > 1) {
        CALL(Card_ForgetHistory, &Moving_Card);
        CALL(Deck_AddOnTop, player, &Moving_Card);
    }
    if (step > 1 || (step == 1 && !CALL(Grave_GetCard, player, kind, &Moving_Card)))
        return Command_State &= ~0x4000u;

    if (step) {
        uint16_t to = player | 0x1a;
        uint16_t from = player | 0x805c;
        CALL(Grave_RemoveCard, player, &Moving_Card);
        CALL(Command_ShowCardMove, Moving_Card & 0xfff, &from, &to);
    }
    uint32_t state = Command_State;
    return Command_State = (state & ~0x7fu) | ((state + 1) & 0x7f);
}

/* the named card goes from the graveyard to the bottom of its owner's deck */
GAME_FN(0x572db0, CDECLCALL, uint32_t, Command_GraveToDeckBottom, (void))
{
    uint32_t player = PLAYER;
    uint32_t kind = CALL(Card_FromKind, ARG(1));
    uint32_t step = STEP;

    if (step > 1) {
        CALL(Card_ForgetHistory, &MOVING);
        CALL(Deck_AddAtBottom, player, &MOVING);
    }
    if (step > 1 || (step == 1 && !CALL(Grave_GetCard, player, kind, &MOVING))) return END_COMMAND();

    if (step) {
        CALL(Grave_RemoveCard, player, &MOVING);
        show_move(MOVING, player | 0x805c, player | 0x5a);
    }
    return NEXT_STEP();
}

/* a card from the graveyard goes to its owner's banished cards */
GAME_FN(0x572e90, CDECLCALL, uint32_t, Command_GraveToBanished, (void))
{
    uint32_t card = card_arg(1);
    uint32_t player = PLAYER;
    uint32_t step = STEP;

    if (step == 0) { NEXT_STEP(); return 0; }
    if (step == 1) {
        CALL(Grave_RemoveCard, player, &card);
        CALL(Card_Copy, &MOVING, &card);
        show_move(MOVING, player | 0x805c, player | 0x805e);
        return NEXT_STEP();
    }
    if (step > 2) return step - 2;

    uint32_t busy = CALL(DuelField_IsBusy);
    if (busy) return busy;
    CALL(Banished_AddCard, &card, 0);
    return END_COMMAND();
}

/* a card from the command's arguments is taken out of its owner's graveyard */
GAME_FN(0x572fb0, CDECLCALL, uint32_t, Command_RemoveFromGrave, (void))
{
    uint32_t word = GAME_VAR(uint16_t, ADDR(Event_Arg2)) << 16 | Event_Arg1;
    uint32_t card = (word & 0xfffff000) | (CALL(Card_FromKind, word & 0xfff) & 0xfff);
    CALL(Grave_RemoveCard, card >> 12 & 1, &card);
    return Command_State &= ~0x4000u;
}

/* the top card of the graveyard goes back to the deck, or to the fusion deck if it is a fusion monster */
GAME_FN(0x573010, CDECLCALL, uint32_t, Command_GraveIntoDeck, (void))
{
    uint32_t player = PLAYER;
    if (STEP) return STATE & 0xff;

    uint16_t *count = &COUNT(player, 6);
    if (!(*count & 0xff)) return END_COMMAND();

    CALL(Card_Copy, &MOVING, CALL(Card_At, player, PLACE_GRAVE, (*count & 0xff) - 1));
    uint16_t from = SPOT(player, PLACE_GRAVE, *count - 1) | 0x8000;
    uint32_t place = CALL(Card_IsFusion, MOVING & 0xfff) ? PLACE_FUSION : PLACE_DECK;
    CALL(Card_TakeAway, player, PLACE_GRAVE, (*count & 0xff) - 1);
    CALL(Card_PutAt, player, place, 0, &MOVING);
    return show_move(MOVING, from, SPOT(player, place, 0));
}

/* a card from the banished cards goes to its owner's graveyard */
GAME_FN(0x573170, CDECLCALL, uint32_t, Command_BanishedToGrave, (void))
{
    uint32_t card = card_arg(1);
    uint32_t owner = card >> 12 & 1;
    uint32_t step = STEP;

    if (step == 0) { NEXT_STEP(); return 0; }
    if (step > 1) {
        CALL(Grave_AddCard, &card);
        return END_COMMAND();
    }

    CALL(Banished_RemoveCard, owner, &card);
    CALL(Card_Copy, &MOVING, &card);
    show_move(MOVING, owner | 0x805e, owner | 0x805c);
    return NEXT_STEP();
}

/* a card from the command's arguments goes straight to its owner's graveyard */
GAME_FN(0x573270, CDECLCALL, uint32_t, Command_PutInGrave, (void))
{
    uint32_t word = GAME_VAR(uint16_t, ADDR(Event_Arg2)) << 16 | Event_Arg1;
    uint32_t card = (word & 0xfffff000) | (CALL(Card_FromKind, word & 0xfff) & 0xfff);
    CALL(Grave_AddCard, &card);
    return Command_State &= ~0x4000u;
}

GAME_FN(0x5732d0, CDECLCALL, uint32_t, Command_HandToGrave, (void))
{
    uint32_t player = PLAYER, index = ARG(1), flags = ARG(3), step = STEP, state = STATE;
    if (!ARG(2)) return player;
    if (step == 0) return (NEXT_STEP() ^ state) & 0x7f;
    if (step == 1) {
        uint32_t *card = (uint32_t *)(ADDR(Player_Hand) + player * SIDE + index * 4);
        CALL(Card_Copy, &MOVING, card);
        *card &= ~0xfffu;
        show_move(MOVING, SPOT(player, PLACE_HAND, index) | 0x8000, SPOT(MOVING >> 12, PLACE_GRAVE, 1) | 0x8000);
        return NEXT_STEP();
    }
    if (step > 2) { END_COMMAND(); return player; }
    CALL(Hand_CloseGaps, player);
    if (flags & 0x20) MOVING = (MOVING & ~0x80000u) | 0x100000;
    if (flags & 1) MOVING |= 0x400000;
    uint32_t result = CALL(Grave_AddCard, &MOVING);
    END_COMMAND();
    return result;
}

GAME_FN(0x573430, CDECLCALL, void, Command_HandToBanished, (void)) {
    uint32_t player = PLAYER, index = Event_Arg1, flags = Event_Arg3;
    if (GAME_VAR(uint16_t, ADDR(Event_Arg2)) == 0) return;
    switch (Command_State & 0x7f) {
    case 0:
        Command_State = ((Command_State + 1) & 0x7f) | (Command_State & 0xffffff80);
        break;
    case 1: {
        uint32_t *slot = (uint32_t *)(ADDR(Player_Hand) + player * 0xd44 + index * 4);
        uint16_t how[2];
        CALL(Card_Copy, &Moving_Card, slot);
        *slot &= 0xfffff000;
        how[0] = (Moving_Card >> 12 & 1) | 0x805e;
        how[1] = (index & 0xff) << 6 | player | 0x8016;
        CALL(Command_ShowCardMove, Moving_Card & 0xfff, &how[1], &how[0]);
        Command_State = ((Command_State + 1) & 0x7f) | (Command_State & 0xffffff80);
        break;
    }
    case 2:
        if (CALL(DuelField_IsBusy) != 0) return;
        if (GAME_VAR(uint16_t, ADDR(Event_Arg2)) != 0) CALL(Hand_CloseGaps, player);
        if (flags & 0x10) Moving_Card = (Moving_Card & 0xffefffff) | 0x80000;
        if (flags & 0x20) Moving_Card = (Moving_Card & 0xfff7ffff) | 0x100000;
        if (flags & 1) Moving_Card |= 0x400000;
        CALL(Banished_AddCard, &Moving_Card, 0);
        END_COMMAND();
        break;
    }
}

GAME_FN(0x5735d0, CDECLCALL, uint32_t, Command_HandToDeck, (void))
{
    uint32_t player = PLAYER, index = ARG(1), step = STEP;
    if (step == 2) {
        CALL(Hand_CloseGaps, player);
        CALL_CDECL(ARG(2) ? AT_Deck_AddOnTop : AT_Deck_AddAtBottom, MOVING >> 12 & 1, &MOVING);
    }
    if (step > 1) return END_COMMAND();
    if (!step) NEXT_STEP();
    uint32_t *card = (uint32_t *)(ADDR(Player_Hand) + player * SIDE + index * 4);
    CALL(Card_Copy, &MOVING, card);
    *card &= ~0xfffu;
    show_move(MOVING, SPOT(player, PLACE_HAND, index) | 0x8000, SPOT(MOVING >> 12, PLACE_DECK, !ARG(2)));
    return NEXT_STEP();
}

GAME_FN(0x573720, CDECLCALL, uint32_t, Command_RemoveFromHand, (void))
{
    uint32_t card = GAME_VAR(uint16_t, ADDR(Event_Arg2)) << 16 | Event_Arg1;
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    CALL(Hand_RemoveCard, player, &card);
    return Command_State &= ~0x4000u;
}

GAME_FN(0x573790, CDECLCALL, uint32_t, Command_AddToHand, (void))
{
    uint32_t card = GAME_VAR(uint16_t, ADDR(Event_Arg2)) << 16 | Event_Arg1;
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    CALL(Hand_AddCard, player, &card);
    return Command_State &= ~0x4000u;
}

GAME_FN(0x573800, CDECLCALL, uint32_t, Command_SwapHandCards, (void))
{
#define HAND(side) (ADDR(Player_Hand) + ((side) & 1) * SIDE)
    uint32_t player = PLAYER, other = 1 - player;
    uint16_t from, to, last;
    switch (STEP) {
    case 0:
        CALL(Hand_AddCard, player, HAND(other) + ARG(2) * 4);
        from = PILE_SPOT(other, PLACE_HAND, ARG(2));
        last = (COUNT(player, 4) & 0x3ff) - 1;
        to = PILE_SPOT(player, PLACE_HAND, last);
        show_move(1, from, to);
        break;
    case 1:
        CALL(Hand_RemoveCard, other, HAND(other) + ARG(2) * 4);
        break;
    case 2:
        CALL(Hand_AddCard, other, HAND(player) + ARG(1) * 4);
        from = PILE_SPOT(player, PLACE_HAND, ARG(1));
        last = (COUNT(other, 4) & 0x3ff) - 1;
        to = PILE_SPOT(other, PLACE_HAND, last);
        show_move(1, from, to);
        break;
    case 3:
        CALL(Hand_RemoveCard, player, HAND(player) + ARG(1) * 4);
        break;
    default:
        return END_COMMAND();
    }
    return NEXT_STEP();
}

GAME_FN(0x573bb0, CDECLCALL, uint32_t, Command_HandMaterialToGrave, (void))
{
    Event_Arg3 = 0x20;
    guest_shift(4);   /* a jmp */
    return CALL(Command_HandToGrave);
}

GAME_FN(0x573bc0, CDECLCALL, uint32_t, Command_HandMaterialToBanished, (void))
{
    Event_Arg3 = 0x20;
    guest_shift(4);   /* a jmp */
    return CALL(Command_HandToBanished);
}

GAME_FN(0x573bd0, CDECLCALL, uint32_t, Command_NegateLastChainLink, (void))
{
    uint8_t turn = Duel_Phase;
    uint32_t n = Chain_Count;
    if ((!(turn & 0x10) || !((Duel_Seats ^ turn) & 1)) && n > 1) { uint8_t *e = (uint8_t *)(ADDR(Chain_LinkStack) + n * 20); e[4] |= 4; if (Event_Arg1) FIELD(uint16_t, e, 4) |= 8; }; return Command_State &= ~0x4000u;
}

/* Records how a monster was summoned, and lets it act again if it came during its own battle phase */
GAME_FN(0x573c30, CDECLCALL, void, Command_MarkSummoned, (void)) {
    uint32_t player = (Event_Current & 0xffff) >> 15;
    uint32_t place = Event_Arg1;
    uint32_t side = player & 1;
    uint32_t side_offset = side * 0xd44;
    uint32_t off = place * 0x90 + side_offset;
    uint32_t how = GAME_VAR(uint8_t, ADDR(Event_Arg2));
    uint32_t word;

    /* bit 0 of how: summoned properly, so it may be brought back from the graveyard */
    if (how & 1) {
        word = FIELD(uint32_t, (void *)ADDR(Place_Card), off);
        word |= 0x4000;
        FIELD(uint32_t, (void *)ADDR(Place_Card), off) = word;
    }
    /* bit 2 of how: a special summon, otherwise it was the turn's normal summon */
    word = FIELD(uint32_t, (void *)ADDR(Place_State), off);
    if (GAME_VAR(uint8_t, ADDR(Event_Arg2)) & 4)
        word |= 8;
    else
        word |= 0x10000;
    FIELD(uint32_t, (void *)ADDR(Place_State), off) = word;

    CALL(Place_SetFlag, player, place, 1, 0);

    /* the phase sits in bits 1 to 3 of Duel_Phase: if it came in its own battle phase,
     * it counts as not having attacked yet */
    uint32_t phase = Duel_Phase;
    if ((phase & 0xe) == (PHASE_BATTLE << 1) && player == (phase & 1)) {
        uint16_t clear = (uint16_t)~(1u << (place & 31));
        FIELD(uint16_t, (void *)ADDR(Player_Attacked), side_offset) &= clear;
    }
    END_COMMAND();
}

/* Sets or clears the "may use" flag of the place the command names, or of the attacker's card */
GAME_FN(0x573cf0, CDECLCALL, uint32_t, Command_SetEffectReady, (void))
{
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15, place = Event_Arg1,
             target = place + Event_Arg3, battle = GAME_VAR(uint16_t, ADDR(Battle_State));
    Place *spot = (Place *)(ADDR(Place_Card) + player * SIDE + target * sizeof(Place));
    /* past the table: the attacker's card if this names its place, else the dummy place after it */
    if (target > 10)
        spot = (Place *)(player == (battle & 1) && place == (battle >> 8 & 7)
                             ? ADDR(Battle_AttackerCard) : ADDR(Battle_TargetCard));
    spot->flags = (spot->flags & 0xfdff) | (GAME_VAR(uint8_t, ADDR(Event_Arg2)) & 1) << 9;
    return Command_State &= ~0x4000u;
}

/* Copies the card named in the command's arguments onto its place on the table. */
GAME_FN(0x573da0, CDECLCALL, uint32_t, Command_SetCard, (void))
{
    uint32_t card = Event_Arg3 << 16 | Event_Arg2;
    uint32_t player = EVENTS.current.player, place = Event_Arg1 & 0xff;
    card = (card & 0xfffff000) | (CALL(Card_FromKind, card & 0xfff) & 0xfff);
    CALL(Card_Copy, PLACE_OF(player, place), &card);
    return END_COMMAND();
}

/* A card leaves the table for the graveyard, or for the banished cards */
GAME_FN(0x573e30, CDECLCALL, uint32_t, Command_PlaceToGrave, (void))
{
    uint32_t player = PLAYER;
    uint32_t place = ARG(1);
    uint32_t banished = ARG(2);
    if (STEP)
        return END_COMMAND();
    uint32_t *card_word = (uint32_t *)CALL(Card_At, player, place, 0);
    *card_word = (*card_word & ~0x80000u) | 0x100000;
    Place *spot = PLACE_OF(player, place);
    if (player == spot->card.owner && (int32_t)place < 5
        && (KIND(spot->card.id) < 0x780 || KIND(spot->card.id) > 0x783) && !banished)
        PLAYER_OF(player)->places[PLACE_ITSELF].state |= 1u << PLAYER_FLAG_LOST_MONSTER;
    CALL(Card_Copy, &MOVING, spot);
    CALL(Place_MoveToGraveOrBanished, player, place, banished);
    uint16_t from = (FIELD(uint8_t, spot, 6) << 8 | (place & 0xff)) << 6 | player;
    uint16_t to = ((banished ? PLACE_BANISHED : PLACE_GRAVE) | 0xc020) << 1 | (MOVING >> 12 & 1);
    show_move(MOVING, from, to);
    return NEXT_STEP();
}

GAME_FN(0x574020, CDECLCALL, uint32_t, Command_SetDuelFlag, (void))
{
    static const uint8_t flag_of_event[] = {
        DUEL_FLAG_NO_EQUIPS_TODAY, DUEL_FLAG_NO_FIELD_SPELLS_TODAY, DUEL_FLAG_NO_LASTING_TRAPS_TODAY,
        DUEL_FLAG_NO_LASTING_SPELLS_TODAY, DUEL_FLAG_NO_TRAPS, DUEL_FLAG_NO_SPELLS, DUEL_FLAG_NO_EQUIPS,
    };
    uint32_t which = EVENTS.current.number - EVENT_NO_EQUIPS_TODAY;
    if (which < 7) {
        uint32_t flag = 1u << flag_of_event[which];
        if (EVENTS.current.args[0]) DUEL.flags |= flag;
        else DUEL.flags &= ~flag;
    }
    return END_COMMAND();
}

/* marks which cards may use their effect this turn */
GAME_FN(0x5740e0, CDECLCALL, uint32_t, Command_ReadyCards, (void))
{
    uint32_t player = PLAYER, busy = CALL(PhaseButtons_IsCurrentBusy);
    if (busy) return busy;
    for (uint32_t side = 0; side < 2; side++)
        for (uint32_t i = 0; i < 5; i++) {
            uint8_t *card = PLACE(side, i);
            if (!(card[6] & 2)) continue;
            switch ((uint16_t)CALL(Card_Kind, ID(card))) {
            case KIND_TIME_WIZARD: case KIND_THE_CLAW_OF_HERMOS: case KIND_MILLA_THE_TEMPORAL_MAGICIAN:
            case KIND_RELINQUISHED: case KIND_BARREL_DRAGON: case KIND_THE_EYE_OF_TIMAEUS:
            case KIND_THOUSAND_EYES_RESTRICT: case KIND_GOBLIN_ELITE_ATTACK_FORCE: case KIND_BAZOO_THE_SOUL_EATER:
                card[7] |= 2;
            }
        }
    for (uint32_t side = 0; side < 2; side++) {
        uint32_t any = CALL(Field_CountActiveBoth, KIND_ANTI_SPELL_FRAGRANCE);
        for (uint32_t i = 5; i < 11; i++) {
            uint8_t *card = PLACE(side, i);
            if (!ID(card) || card[6] & 2) continue;
            uint16_t kind = (uint16_t)CALL(Card_Type, ID(card));
            if (kind == TYPE_TRAP || kind == TYPE_SPELL && (side == player || !any)) card[7] |= 4;
        }
    }
    return END_COMMAND();
}

/* clears the flags that only last until the turn ends */
GAME_FN(0x574230, CDECLCALL, uint32_t, Command_ClearTurnFlags, (void)) {
    CALL(Duel_PlayTurnCue, PLAYER);
    for (uint32_t player = 0; player < 2; player++)
        for (uint32_t i = 0; i < 12; i++)
            PLACE_OF(player, i)->state &= 0xffff;
    DUEL.flags &= 0xffff;
    for (uint32_t player = 0; player < 2; player++) {
        Player *side = &PLAYERS[player];
        for (int i = 0; i < side->hand_count; i++) side->hand[i].word &= ~0xe00000u;
        for (int i = 0; i < side->deck_count; i++) side->deck[i].word &= ~0xe00000u;
        for (int i = 0; i < side->fusion_count; i++) side->fusion[i].word &= ~0xe00000u;
        for (int i = 0; i < side->grave_count; i++) side->grave[i].word &= ~0xe00000u;
        for (int i = 0; i < side->banished_count; i++) side->banished[i].word &= ~0xe00000u;
    }
    CALL(Field_CountDownMarks);
    return END_COMMAND();
}
