/* Moving cards between table, hand, deck and graveyard */
#include "../cards.h"

GAME_FN(0x575750, CDECLCALL, void, Place_MoveTo, (uint32_t unused, uint32_t from, uint32_t to)) {
    uint32_t from_player = from & 0xff;
    uint32_t from_place = (from >> 8) & 0xff;
    uint32_t to_player = to & 0xff;
    uint32_t to_place = (to >> 8) & 0xff;

    if (PLACE_OF(from_player, from_place)->card.id == 0) return;
    if (PLACE_OF(to_player, to_place)->card.id != 0) return;
    CALL(Event_Post, EVENT_OF(from_player, EVENT_MOVE_TO_PLACE), from, to, 0);
    CALL(Monster_ControlChanged, from, to);
}

/* Swaps the cards lying at two places on the table, both of which must hold one */
GAME_FN(0x575800, CDECLCALL, uint32_t, Field_SwapPlaces,
        (uint32_t player, uint32_t spot1, uint32_t spot2))
{
    uint32_t place1 = (spot1 >> 8) & 0xff;
    uint32_t index1 = (spot1 & 1) * 0x351 + place1 * 0x24;
    if ((*(uint16_t *)(ADDR(Place_Card) + index1 * 4) & 0xfff) == 0)
        return place1 * 0x90;

    uint32_t place2 = (spot2 >> 8) & 0xff;
    uint32_t index2 = (spot2 & 1) * 0x351 + place2 * 0x24;
    if ((*(uint16_t *)(ADDR(Place_Card) + index2 * 4) & 0xfff) == 0)
        return place2 * 0x90;

    CALL(Event_Post, EVENT_OF(player, EVENT_SWAP_PLACES), spot1, spot2, 0);
    CALL(Monster_ControlChanged, spot1, spot2);
    return CALL(Monster_ControlChanged, spot2, spot1);
}

GAME_FN(0x5758a0, CDECLCALL, uint32_t, Hand_ToDeck, (uint32_t player, uint32_t index, uint32_t how))
{
    uint32_t word = *(uint32_t *)CALL(Card_At, player, PLACE_HAND, index);
    uint32_t owner = word >> 12 & 1;
    uint32_t from = (player & 1) | PLACE_HAND << 1 | Card_Serial(word) << 8;
    uint32_t to = owner | PLACE_DECK << 1 | (how == 0) << 8;
    return CALL(Event_Post, EVENT_MOVE_CARD, from, to, 0);
}

/* a card used as fusion material goes back to the fusion pile, otherwise to the deck */
GAME_FN(0x575900, CDECLCALL, void, Grave_ToDeck, (uint32_t player, uint32_t serial, uint32_t how))
{
    if ((int32_t)CALL(Grave_FindCopy, player, serial) < 0)
        return;
    uint32_t card = CALL(Card_IdFromSerial, serial);
    uint32_t place = CALL(Card_IsFusion, card) ? PLACE_FUSION : PLACE_DECK;
    uint32_t how_bits = ((how & 0xffff0000) | (how == 0)) << 7;
    uint32_t from = (player & 1) | PLACE_GRAVE << 1 | (serial & 0xff) << 8;
    uint32_t to = ((how_bits | place) << 1) | (player & 1);
    CALL(Event_Post, EVENT_MOVE_CARD, from, to, 0);
}

GAME_FN(0x575970, CDECLCALL, uint32_t, Hand_Discard, (uint32_t player, int32_t index, uint32_t to_grave))
{
    uint32_t card = CALL(Card_At, player, PLACE_HAND, index, to_grave);
    return CALL(Hand_Remove, player, index, card, to_grave);
}

/* sends a card from the hand to the graveyard, and posts that it happened */
GAME_FN(0x5759a0, CDECLCALL, uint32_t, Hand_Remove, (uint32_t player, int32_t index, Card *card, int32_t how)) {
    if (index < 0) return (uint32_t)index;

    CALL(Hand_SendToGrave, player, card, (uint32_t)(how != 0));
    if (player == card->owner) {
        CALL(Field_CountMagicThorn, player, 1);
    }
    CALL(Field_RunForcedRequisition, player);
    return CALL(Trigger_Post, TURN_OF, 0x1e, player & 0xff);
}

/* costs 2000 when the card was taken with Graverobber */
GAME_FN(0x575a10, CDECLCALL, void, Hand_Use, (uint32_t player, int32_t index))
{
    if (index < 0)
        return;
    uint32_t *card = (uint32_t *)CALL(Card_At, player, PLACE_HAND, index);
    CALL(Hand_Remove, player, index, card, 0);
    uint32_t word = *card;
    if (CALL(Player_FindStolenCard, player, Card_Serial(word))) {
        CALL(Event_ShowCard, player, CALL(Card_FromKind, KIND_GRAVEROBBER));
        CALL(Player_TakeDamage, player, 2000);
    }
}

/* the card goes from the hand to its owner's banished cards */
GAME_FN(0x575a80, CDECLCALL, uint32_t, Card_Banish, (uint32_t player, uint32_t *card, uint32_t how))
{
    uint32_t word = *card;
    uint32_t owner = word >> 12 & 1;
    uint32_t to = (uint32_t)PLAYER_OF(owner)->banished_count << 8 | owner | PLACE_BANISHED << 1;
    uint32_t from = (player & 1) | PLACE_HAND << 1 | Card_Serial(word) << 8;
    return CALL(Event_Post, EVENT_MOVE_CARD, from, to, how);
}

/* Sends a card from the hand to the graveyard, unless Dark Magician of Chaos on the table banishes it instead */
GAME_FN(0x575af0, CDECLCALL, void, Hand_SendToGrave, (uint32_t player, uint32_t *card, uint32_t how)) {
    if (CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS) != 0) {
        CALL(Card_Banish, player, card, how);
        return;
    }
    uint32_t word = *card;
    uint32_t owner = word >> 12 & 1;
    send_message(EVENT_MOVE_CARD, SERIAL(word) << 8 | (player & 1) | PLACE_HAND * 2, owner | 0x11c, how);

    uint32_t id = KIND(*(uint16_t *)card & 0xfff);
    int queue = 0;
    if (id > KIND_MINAR) {
        queue = id == KIND_SWORD_OF_DEEP_SEATED || id == KIND_BEAST_OF_GILFER;
    } else if (id == KIND_MINAR || id == KIND_BROWW_HUNTSMAN_OF_DARK_WORLD) {
        queue = (how & 1) != 0 && (*card >> 12 & 1) == player;
    } else if (id == KIND_WINGED_SAGE_FALCOS) {
        queue = 1;
    }
    if (queue) {
        word = *card;
        CALL(Effect_Queue, ((word & 0xfffff7c9) << 0x13) | (word & 0xfff) | 0x3e4e0000, SERIAL(word), 0);
    }

    CALL(Field_CountCoffinSeller, *card >> 12 & 1, 1);

    word = *card;
    CALL(Trigger_Post, TURN_OF, 0x1f, SERIAL(word) | (how & 1) << 16);
}

/* Sends a card from the graveyard to the hand, or back to the fusion pile if it is fusion material. */
GAME_FN(0x575c40, CDECLCALL, uint32_t, Grave_ToHand, (uint32_t player, uint32_t *card)) {
    volatile uint16_t *card_low = (volatile uint16_t *)card;
    volatile uint8_t *hand_count = (volatile uint8_t *)(ADDR(Player_HandCount) + (player & 1u) * 0xd44u);

    if ((int32_t)CALL(Grave_FindCard, player, (uint32_t)card) < 0)
        return 0;

    uint32_t id = (uint32_t)(*card_low) & 0xfffu;
    uint32_t count = (uint32_t)(*hand_count);
    uint32_t is_fusion = CALL(Card_IsFusion, id);
    uint32_t word = *(volatile uint32_t *)card;

    uint32_t to_spot = (PLACE_HAND + (is_fusion != 0 ? 1u : 0u)) | (count << 7);
    uint32_t to = (to_spot << 1) | (player & 1u);

    uint32_t serial = (((word >> 24) & 0x7fu) << 1);
    serial = (serial + ((word >> 12) & 1u)) & 0xffu;
    uint32_t grave_spot = (player & 1u) | (PLACE_GRAVE << 1);
    uint32_t from = (serial << 8) | grave_spot;

    CALL(Event_Post, EVENT_MOVE_CARD, from, to, 0u);

    id = (uint32_t)(*card_low) & 0xfffu;
    if (CALL(Card_IsFusion, id) != 0)
        return 1;

    count = (uint32_t)(*hand_count);
    id = (uint32_t)(*card_low) & 0xfffu;
    uint32_t kind = CALL(Card_Kind, id);

    uint32_t number = ((player != 0) ? 0x8000u : 0u) | EVENT_SHOW_HAND_CARD;
    CALL(Event_Post, number, kind, count, 0u);
    return 1;
}

/* Grave_ToHand, but the card being shown is credited to the effect's player */
GAME_FN(0x575d50, CDECLCALL, uint32_t, Grave_ToHandBy, (Effect *effect, uint32_t player, Card *card)) {
    if ((int32_t)CALL(Grave_FindCard, player, card) < 0) return 0;

    uint32_t side = player & 1;
    uint32_t secret = effect->player != player;
    uint32_t id = card->id;
    uint32_t hand_count = PLAYER_OF(side)->hand_count;
    uint32_t fusion = CALL(Card_IsFusion, id);
    uint32_t from = side | PLACE_GRAVE << 1 | Card_Serial(card->word) << 8;
    uint32_t to = side | (fusion ? PLACE_FUSION : PLACE_HAND) << 1 | hand_count << 8;
    CALL(Event_Post, EVENT_MOVE_CARD, from, to, secret);

    if (CALL(Card_IsFusion, card->id)) return 1;
    uint32_t by = effect->player;
    hand_count = PLAYER_OF(by)->hand_count;
    uint32_t kind = CALL(Card_Kind, card->id);
    CALL(Event_Post, EVENT_OF(effect->player, EVENT_SHOW_HAND_CARD), kind, hand_count, 0);
    return 1;
}

/* takes a card from the graveyard into the other player's hand */
GAME_FN(0x575e80, CDECLCALL, uint32_t, Grave_ToOpponentsHand, (Effect *effect, uint32_t player, Card *picked))
{
    if ((int)CALL(Grave_FindCard, player, picked) < 0) return 0;
    uint32_t secret = effect->player != 1 - player, other = -1 - player & 1,
        count = COUNT(other, 4) & 0xff, moved = picked->word;
    uint32_t place = CALL(Card_IsFusion, moved & 0xfff) ? PLACE_FUSION : PLACE_HAND;
    moved = picked->word;
    send_message(EVENT_MOVE_CARD, (player & 1) | PLACE_GRAVE << 1 | Card_Serial(moved) << 8,
        (place | (count & 0xff) << 7) << 1 | other, secret);
    if (!CALL(Card_IsFusion, FIELD(uint16_t, picked, 0) & 0xfff)) {
        count = COUNT(-1 - effect->player, 4) & 0xff;
        send_message(effect->player ? EVENT_SHOW_HAND_CARD : EVENT_SHOW_HAND_CARD | 0x8000,
            CALL(Card_Kind, FIELD(uint16_t, picked, 0) & 0xfff), count, 0);
    }
    return 1;
}

GAME_FN(0x575fe0, CDECLCALL, uint32_t, Grave_Banish, (uint32_t player, uint32_t *card, uint32_t how)) {
    CALL(Card_FindLocation, Card_Serial(*card));

    uint32_t owner = player & 1;
    uint32_t to = (how & 0xffff0000u) | owner | 0x11eu;
    uint32_t from = Card_Serial(*card) << 8 | owner | 0x1cu;

    return CALL(Event_Post, EVENT_MOVE_CARD, from, to, how != 0);
}

/* posts the event that moves the first deck card of the given kind to the hand */
GAME_FN(0x576050, CDECLCALL, uint32_t, CardBank_FindAndPost, (uint32_t player, uint32_t kind)) {
    uint32_t owner = player & 1;
    uint8_t *bankbase = &Player_HandCount + owner * 0xd44u;
    uint16_t counts = *(uint16_t *)bankbase;    /* hand_count, then deck_count */
    if ((counts & 0xff00u) == 0)
        return 0;
    uint32_t deck_count = (uint32_t)(counts >> 8);
    uint32_t *entries = (uint32_t *)(bankbase + 0x80c); /* the deck */
    for (uint32_t i = 0; i < deck_count; i++) {
        uint32_t entry = entries[i];
        uint16_t id = (uint16_t)CALL(Card_Kind, entry & 0xfff);
        if (id == (uint16_t)kind) {
            uint32_t arg3 = ((uint32_t)(counts & 0xff) << 8) | (owner | PLACE_HAND << 1);
            uint32_t arg2 = (Card_Serial(entry) << 8) | (owner | PLACE_DECK << 1);
            CALL(Event_Post, EVENT_MOVE_CARD, arg2, arg3, 0);
            return 1;
        }
    }
    return 0;
}

/* packs the byte-sized arguments into the three event arguments */
GAME_FN(0x576110, CDECLCALL, uint32_t, Event_PutOnField,
        (uint32_t player, uint32_t place, uint32_t index, uint32_t card_owner, uint32_t card_copy,
         uint32_t face_up, uint32_t defense)) {
    uint32_t from = (player & 1) | (place & 0x7f) << 1 | (index & 0xff) << 8;
    uint32_t serial = (card_copy & 0x7f) << 1 | (card_owner & 1);
    uint32_t how = (defense & 0xff) << 8 | (face_up & 0xff);
    return CALL(Event_Post, EVENT_PUT_ON_FIELD, from, serial, how);
}

/* Marks the monster places that hold a face down monster; if there are more than one, they get shuffled */
GAME_FN(0x576170, CDECLCALL, void, Field_ShuffleSetMonsters, (uint32_t player, uint32_t mask)) {
    uint32_t random = CALL(Rand_Next); /* _rand */
    int count = 0;
    uint8_t *flags = (uint8_t *)(ADDR(Place_Flags) + 0xd44u * (player & 1u));

    for (int place = 0; place < 5; place++) {
        uint32_t card = *(uint32_t *)(flags - 6);
        uint16_t state = *(uint16_t *)flags;
        /* empty, face up, or in attack position: takes no part in the shuffle */
        if ((card & 0xfff) == 0 || (state & 2) != 0 || (state & 1) == 0) {
            mask &= ~(1u << place);
        } else {
            count++;
        }
        flags += 0x90;
    }

    if (count > 1) {
        uint32_t id = EVENT_OF(player, EVENT_SHUFFLE_SET_MONSTERS);
        CALL(Event_Post, id, random, random >> 16, mask);
    }
}

typedef struct CardRef {
    uint16_t id;      /* 0x00 */
    uint16_t flags;   /* 0x02 */
    uint8_t  flags4;  /* 0x04 */
} CardRef;
_Static_assert(offsetof(CardRef, id) == 0 && offsetof(CardRef, flags) == 2 && offsetof(CardRef, flags4) == 4, "CardRef");

/* checks whether a card can be played onto a place of the given player */
GAME_FN(0x576200, CDECLCALL, uint32_t, Card_CanPlay,
        (CardRef *card, uint32_t player, int32_t place, int32_t mode)) {
    Place *spot = PLACE_OF(player, place);
    uint32_t target_id = spot->card.id;
    if (target_id == 0)
        return 0;

    uint32_t leaving = 1u << (((player << 4) + (uint32_t)place) & 31u);
    if (Place_Leaving & leaving)
        return 0;

    uint32_t kind = (((uint32_t)place * 0x90u) & 0xffff0000u) | card->id;
    if ((uint16_t)CALL(Card_Type, kind) == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place))
        return 0;

    if ((card->flags4 & 0x10) && mode != 0) {
        uint32_t user = 1u - ((card->flags >> 14 & 1) ^ (card->flags & 1));
        if (player == user && place >= 5) {
            if ((uint16_t)CALL(Card_Type, target_id) == TYPE_TRAP) {
                if ((uint16_t)CALL(Card_Kind, target_id) != KIND_FAKE_TRAP)
                    return 0;
                if (!spot->used_up)
                    return 0;
            }
        }
    }
    return 1;
}

/* leaves only the places this card can do something to */
GAME_FN(0x576300, CDECLCALL, uint32_t, Field_KeepAffected, (uint32_t card, uint32_t spots, uint32_t extra)) {
    uint32_t kept = 0;
    for (uint32_t player = 0; player < 2; player++) {
        for (uint32_t place = 0; place < 11; place++) {
            uint32_t bit = 1u << (player * 16 + place);
            if (!(spots & bit)) continue;
            if (CALL(Card_CanPlay, card, player, place, extra) != 0) kept |= bit;
        }
    }
    return kept;
}

/* shuffles the hand; the random seed goes into the event */
GAME_FN(0x5797e0, CDECLCALL, uint32_t, Hand_PostShuffle, (uint32_t player)) {
    uint32_t seed = CALL(Rand_Next);
    return CALL(Event_Post, EVENT_OF(player, EVENT_SHUFFLE_HAND), seed, seed >> 16, 0);
}
