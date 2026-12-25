/* Putting cards on places, taking them off, their flags */
#include "../types/battle.h"

GAME_FN(0x5674b0, CDECLCALL, uint32_t, Place_ForgetHistory, (uint32_t player, int32_t place)) {
    return CALL(Card_ForgetHistory, &PLACE_OF(player, place)->card);
}

/* puts a monster into an empty monster zone of a player's side: clears the place, copies the card in,
 * stamps it as newly put down and marks it as stolen when it changed owners */
GAME_FN(0x568610, CDECLCALL, void, Place_PutMonster,
    (uint32_t side, int32_t zone, Card *card, uint32_t defense, uint32_t face_up))
{
    uint32_t side_off = (side & 1) * 0xd44;
    uint32_t place_off = (uint32_t)zone * 0x90 + side_off;
    Place *place = (Place *)(ADDR(Place_Card) + place_off);

    CALL(MemZero, place, sizeof(Place));
    CALL(Card_Copy, place, card);

    place->stamp = Place_NextStamp;
    Place_NextStamp = (uint16_t)(Place_NextStamp + 1);

    /* bit 0: defense, bit 1: face up, bit 9: its effect can be used */
    uint16_t old_flags = place->flags;
    uint32_t new_bits = ((face_up & 1) | 0x100) << 1;
    place->flags = (uint16_t)(((old_flags & 0xfffc) ^ (defense & 1)) | new_bits);

    GAME_VAR(uint32_t, ADDR(Place_State) + place_off) |= 1u << PLACE_FLAG_POSITION_LOCKED;

    uint32_t stolen = side != (card->word >> 12 & 1);
    CALL(Place_SetFlag, side, zone, PLACE_FLAG_STOLEN, stolen);

    GAME_VAR(uint16_t, ADDR(Player_Attacked) + side_off) &= (uint16_t)~(1u << ((uint32_t)zone & 31));
}

/* lays a spell or trap card down in one of the zones */
GAME_FN(0x5686e0, CDECLCALL, void, Place_PutSpell, (uint32_t player, int32_t idx, Card *src, int32_t flag)) {
    Place *place = (Place *)((uint8_t *)ADDR(Place_Card) + (uint32_t)idx * 0x90 + (player & 1) * 0xd44);
    uint32_t kind = (uint16_t)(FIELD(uint16_t, src, 0) & 0xfff);

    CALL(MemZero, place, 0x90);
    CALL(Card_Copy, place, src);
    place->stamp = Place_NextStamp;
    Place_NextStamp = (uint16_t)(Place_NextStamp + 1);
    uint16_t flags = place->flags;
    place->value = 0;
    /* keeps the other flags (may_use among them), sets face_up */
    place->flags = (uint16_t)((flags & 0xfbc0) | (flag & 1) << 1);
    CALL(Place_SetFlag, player, idx, PLACE_FLAG_STOLEN, (uint32_t)(player != src->owner));
    if (flag == 0 && (uint16_t)CALL(Card_Type, kind) == TYPE_SPELL
        && (uint16_t)CALL(Card_SpellIcon, kind) != 5    /* not quick-play */
        && CALL(Field_CountActiveBoth, KIND_ANTI_SPELL_FRAGRANCE) == 0) {
        place->may_use = 1;
    }
}

/* Removes every link on the table whose card lies at the given place. */
GAME_FN(0x56a490, CDECLCALL, uint32_t, Place_DropLinks, (uint32_t player, uint32_t place)) {
    uint16_t match = (uint16_t)((player & 0xff) | ((place & 0xff) << 8));

    for (uint32_t side = 0; side < 2; side++) {
        for (uint32_t spot = 0; spot < 12; spot++) {
            Place *here = PLACE_OF(side, spot);
            for (int i = 0; i < here->link_count; i++) {
                uint8_t type = here->links[i].type;
                if (type >= LINK_EQUIP && type <= LINK_FIELD && type != LINK_MARK && here->link_from[i] == match) {
                    CALL(Place_RemoveLink, side, spot, i);
                    i--;
                }
            }
        }
    }
    return 2;
}

GAME_FN(0x56a570, CDECLCALL, uint32_t, Place_MoveToGrave, (uint32_t player, int32_t place)) {
    CALL(Grave_AddCard, &PLACE_OF(player, place)->card.word);
    CALL(Place_DropLinks, player, place);
    return CALL(Place_Clear, player, place);
}

GAME_FN(0x56a5c0, CDECLCALL, uint32_t, Place_Clear, (uint32_t player, int32_t place)) {
    return CALL(MemZero, &PLACE_OF(player, place)->card, sizeof(Place));
}

GAME_FN(0x56a600, CDECLCALL, uint32_t, Place_MoveToBanished, (uint32_t player, uint32_t place)) {
    CALL(Banished_AddCard, &PLACE_OF(player, place)->card.word, 0);
    CALL(Place_DropLinks, player, place);
    return CALL(Place_Clear, player, place);
}

GAME_FN(0x56a650, CDECLCALL, void, Place_MoveToGraveOrBanished, (uint32_t player, uint32_t place, uint32_t banished)) {
    if (banished != 0) {
        CALL(Place_MoveToBanished, player, place);
        return;
    }
    CALL(Place_MoveToGrave, player, place);
}

GAME_FN(0x56a680, CDECLCALL, uint32_t, Place_MoveToHand, (uint32_t player, uint32_t place)) {
    Card *card = &PLACE_OF(player, place)->card;

    if (CALL(Card_IsFusion, card->id) == 0) {
        CALL(Hand_AddCard, card->owner, card);
    } else {
        CALL(Fusion_AddCard, card->owner, card);
    }

    CALL(Place_DropLinks, player, place);
    return CALL(Place_Clear, player, place);
}

GAME_FN(0x56a700, CDECLCALL, uint32_t, Place_MoveToDeck, (uint32_t player, int32_t place)) {
    Card *card = &PLACE_OF(player, place)->card;

    if (CALL(Card_IsFusion, card->id) == 0) {
        CALL(Deck_AddOnTop, card->owner, card);
    } else {
        CALL(Fusion_AddCard, card->owner, card);
    }

    CALL(Place_DropLinks, player, place);
    return CALL(Place_Clear, player, place);
}

/* the card word in a hand slot, one of the piles, on the table, or in the current fight */
GAME_FN(0x5700f0, CDECLCALL, uint32_t, Card_At, (uint32_t player, uint32_t zone, int32_t idx)) {
    Card *card;
    switch (zone) {
    case PLACE_HAND:
        card = PLAYER_OF(player)->hand + idx;
        break;
    case PLACE_FUSION:
        card = PLAYER_OF(player)->fusion + idx;
        break;
    case PLACE_DECK:
        card = PLAYER_OF(player)->deck + idx;
        break;
    case PLACE_GRAVE:
        card = PLAYER_OF(player)->grave + idx;
        break;
    case PLACE_BANISHED:
        card = PLAYER_OF(player)->banished + idx;
        break;
    default: {
        int32_t place = zone + idx;
        if (place <= PLACE_FIELD)
            card = &PLACE_OF(player, place)->card;
        else if (player == BATTLE.attacker && zone == BATTLE.attacker_place)
            card = &BATTLE.attacker_copy.card;
        else
            card = &BATTLE.target_copy.card;
        break;
    }
    }
    return (uint32_t)card;
}

/* the id of the card Card_At() would find */
GAME_FN(0x570230, CDECLCALL, uint32_t, Card_IdAt, (uint32_t player, uint32_t zone, int32_t idx)) {
    Player *self = PLAYER_OF(player);
    switch (zone) {
    case PLACE_HAND:
        return self->hand[(uint32_t)idx].id;
    case PLACE_FUSION:
        return self->fusion[(uint32_t)idx].id;
    case PLACE_DECK:
        return self->deck[(uint32_t)idx].id;
    case PLACE_GRAVE:
        return self->grave[(uint32_t)idx].id;
    case PLACE_BANISHED:
        return self->banished[(uint32_t)idx].id;
    }

    int32_t place = (int32_t)(zone + (uint32_t)idx);
    if (place < PLACE_HAND)
        return PLACE_OF(player, (uint32_t)place)->card.id;

    if (player == BATTLE.attacker && zone == BATTLE.attacker_place)
        return BATTLE.attacker_copy.card.id;
    return BATTLE.target_copy.card.id;
}

GAME_FN(0x5703a0, CDECLCALL, uint32_t, Card_IsInDefense, (uint32_t player, int32_t place, int32_t idx)) {
    if (place >= PLACE_HAND && place <= PLACE_BANISHED)
        return 0;
    int32_t spot = place + idx;
    if (spot > PLACE_FIELD) {
        if (player == (BATTLE.state & 1) && place == ((BATTLE.state >> 8) & 7))
            return BATTLE.attacker_copy.defense;
        return BATTLE.target_copy.defense;
    }
    return PLACE_OF(player, spot)->defense;
}

GAME_FN(0x570420, CDECLCALL, uint32_t, Card_IsFaceUp, (uint32_t player, uint32_t place, int32_t idx)) {
    switch (place) {
    case PLACE_HAND:
        if (player != (Duel_Seats & 1) && !CALL(Player_HandIsOpen, player))
            return 0;
        return 1;
    case PLACE_FUSION:
        return 0;
    case PLACE_DECK:
        return CALL(Hand_IsParasite, player, ADDR(Player_Deck) + ((uint32_t)idx + (player & 1) * 849) * 4);
    case PLACE_GRAVE:
        return 1;
    case PLACE_BANISHED: {
        uint32_t slot = (uint32_t)idx + (player & 1) * 849 * 2;
        uint8_t how = *(volatile uint8_t *)(ADDR(Player_BanishedHow) + slot * 2);
        if (how == 0x40)
            return (*(volatile uint8_t *)(ADDR(Player_BanishedHowHigh) + slot * 2) >> 1) & 1;
        if (how == 0x80)
            return 0;
        return 1;
    }
    }

    int32_t spot = (int32_t)(place + (uint32_t)idx);
    if (spot > PLACE_FIELD) {
        uint32_t state = Battle_State & 0xffff;
        uint32_t copy = (player == (state & 1) && place == ((state >> 8) & 7))
            ? ADDR(Battle_AttackerCard) : ADDR(Battle_TargetCard);
        return (*(volatile uint8_t *)(copy + 6) >> 1) & 1;
    }
    return (*(volatile uint8_t *)(ADDR(Place_Flags) + (uint32_t)spot * 144 + (player & 1) * 849 * 4) >> 1) & 1;
}

/* how many cards lie in one of a player's piles; for a table spot, whether one lies there */
GAME_FN(0x570560, CDECLCALL, uint32_t, Place_CountCards, (uint32_t player, int32_t place)) {
    switch (place) {
    case PLACE_HAND:     return PLAYER_OF(player)->hand_count;
    case PLACE_FUSION:   return PLAYER_OF(player)->fusion_count;
    case PLACE_DECK:     return PLAYER_OF(player)->deck_count;
    case PLACE_GRAVE:    return PLAYER_OF(player)->grave_count;
    case PLACE_BANISHED: return PLAYER_OF(player)->banished_count;
    }
    return PLACE_OF(player, place)->card.id != 0;
}

GAME_FN(0x570670, CDECLCALL, void, Duel_SetFlag, (uint32_t flag, int32_t on)) {
    if (on != 0) {
        DUEL.flags |= 1u << (flag & 31);
        return;
    }
    DUEL.flags &= ~(1u << (flag & 31));
}

/* sets or clears one of a player's flags, which live in the state word of the place that stands for the player */
GAME_FN(0x5706b0, CDECLCALL, void, Player_SetFlag, (uint32_t player, uint32_t flag, int32_t set)) {
    uint32_t mask = 1u << (flag & 31);
    uint32_t *state = (player & 1)
        ? &GAME_VAR(uint32_t, ADDR(Player_State) + 0xd44)
        : &Player_State;
    uint32_t word = *state;
    *state = set ? word | mask : word & ~mask;
}

GAME_FN(0x570710, CDECLCALL, void, Place_SetFlag, (uint32_t player, int32_t place, uint32_t flag, int32_t set)) {
    uint32_t *state = (uint32_t *)(ADDR(Place_State) + (uint32_t)place * 0x90 + (player & 1) * 0xd44);
    if (set != 0) {
        *state = *state | (1u << (flag & 31));
    } else {
        *state = *state & ~(1u << (flag & 31));
    }
}

/* takes a card out of wherever it lies */
GAME_FN(0x570790, CDECLCALL, void, Card_TakeAway, (uint32_t player, uint32_t zone, int32_t idx)) {
    Card *card = (Card *)CALL(Card_At, player, zone, idx);
    switch (zone) {
    case PLACE_HAND:
        CALL(Hand_EmptySlot, player, idx);
        CALL(Hand_CloseGaps, player);
        return;
    case PLACE_FUSION:
        CALL(Fusion_RemoveCard, player, card);
        return;
    case PLACE_DECK:
        CALL(Deck_RemoveCard, player, card);
        return;
    case PLACE_GRAVE:
        CALL(Grave_RemoveCard, player, card);
        CALL(Prohibition_ForgetCard, &card->word);
        return;
    case PLACE_BANISHED:
        CALL(Banished_RemoveCard, player, card);
        return;
    }

    int32_t place = (int32_t)(zone + (uint32_t)idx);
    if (place <= PLACE_FIELD) {
        CALL(Place_DropLinks, player, place);
        CALL(MemZero, PLACE_OF(player, (uint32_t)place), 0x90);
        Place_Leaving &= ~(1u << ((player * 16 + place) & 31));
        return;
    }

    Place *copy = &BATTLE.target_copy;
    if (player == BATTLE.attacker && zone == BATTLE.attacker_place)
        copy = &BATTLE.attacker_copy;
    CALL(MemZero, copy, 0x90);
}

GAME_FN(0x5708d0, CDECLCALL, void, Card_PutAt, (uint32_t player, int32_t place, uint32_t flags, uint32_t *card)) {
    switch (place) {
    case PLACE_HAND:
        CALL(Hand_AddCard, player, card);
        break;
    case PLACE_FUSION:
        CALL(Fusion_AddCard, player, card);
        break;
    case PLACE_DECK:
        if (flags == 0) {
            CALL(Deck_AddOnTop, player, card);
        } else {
            CALL(Deck_AddAtBottom, player, card);
        }
        break;
    case PLACE_GRAVE:
        CALL(Grave_AddCard, card);
        break;
    case PLACE_BANISHED:
        CALL(Banished_AddCard, card, flags);
        break;
    default:
        if (place < PLACE_SPELL) {
            CALL(Place_PutMonster, player, place, card, (flags >> 8) & 0xff, flags & 0xff);
        } else {
            CALL(Place_PutSpell, player, place, card, flags & 0xff);
        }
        break;
    }
    if (((*card >> 12) & 1) == player && place != PLACE_GRAVE && place > PLACE_FIELD) {
        CALL(Prohibition_ForgetCard, card);
    }
}
