/* Drawing, and cards sent straight from hand or deck */
#include "../types/chain.h"
#include "../types/events.h"

/* Draws count cards from a player's deck and runs what watches the draws */
GAME_FN(0x578860, CDECLCALL, void, Player_DrawCards, (uint32_t player, int32_t count, int32_t flag)) {
    uint32_t hand_index = GAME_VAR(uint8_t, ADDR(Player_HandCount) + (player & 1) * sizeof(Player));
    uint32_t places = ((uint32_t)(uint8_t)(1 - (uint8_t)player) << 16) | (player & 0xff);
    uint32_t has_crush_card = CALL(Player_HasMark, player, KIND_CRUSH_CARD);
    int removed_spell = 0;
    if (count == 0) return;
    if (has_crush_card != 0) {
        uint32_t crush_id = CALL(Card_FromKind, KIND_CRUSH_CARD);
        CALL(Event_ShowCard, 1 - player, crush_id);
    }
    if (count > 0) {
        uint32_t *card = (uint32_t *)(ADDR(Player_Deck) + (player & 1) * sizeof(Player));
        uint32_t side = EVENT_OF(player, 0);
        do {
            int keep = 1;
            uint32_t word;
            CALL(Event_Post, side | EVENT_DRAW, 1, 1, 0);
            word = *card;
            if ((uint16_t)CALL(Card_Kind, word & 0xfff) == KIND_PARASITE_PARACIDE &&
                CALL(Hand_IsParasite, player, card) != 0) {
                uint32_t drawn = *card;
                if (CALL(Effect_Queue, (drawn & 0xfff) | (player << 31) | 0x365f0000,
                         ((drawn >> 12) & 1) + ((drawn >> 24) & 0x7f) * 2, places) == 0) {
                    uint32_t parasites = CALL(Hand_IsParasite, player, card);
                    CALL(Event_PostFlag, player, PLACE_ITSELF, parasites - 1);
                }
            } else if (flag != 0 || has_crush_card != 0) {
                uint32_t id = *card & 0xfff;
                CALL(Event_ShowFlip, player, id);
                uint32_t kind = CALL(Card_Kind, id, hand_index, 0);
                CALL(Event_Post, side | EVENT_SHOW_HAND_CARD, kind, hand_index, 0);
                if (has_crush_card != 0 && CALL(Card_IsMonster, id) != 0 &&
                    (uint16_t)CALL(Card_Attack, id) >= 1500) {
                    CALL(Hand_DestroyCard, player, hand_index, card, 1);
                    keep = 0;
                } else if (flag != 0 && (uint16_t)CALL(Card_Type, id) == TYPE_SPELL) {
                    CALL(Hand_Remove, player, hand_index, card, 1);
                    removed_spell = 1;
                    keep = 0;
                }
            }
            if (keep) hand_index++;
            card++;
            count--;
        } while (count != 0);
    }
    {
        uint32_t place_index = PLACE_SPELL;
        uint32_t *spell_card = (uint32_t *)(ADDR(SpellPlace_Card) + ((0xffffffffu - player) & 1) * sizeof(Player));
        do {
            if ((uint16_t)CALL(Card_Kind, *spell_card & 0xfff) == KIND_APPROPRIATE) {
                uint32_t state = spell_card[0x23];
                uint32_t flags = *(uint8_t *)((uint32_t)spell_card + 6);
                if (((flags >> 1) & ~(state >> 5) & ~(state >> 1) & 1) != 0) {
                    uint32_t word = *spell_card;
                    uint32_t effect = (((place_index & 0x1f) | 0x3620) << 16) |
                                      ((((uint32_t)0 - (player + 1)) << 31) & 0xb6200000u) |
                                      (word & 0xfff);
                    CALL(Effect_Queue, effect,
                         ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2,
                         places);
                }
            }
            place_index++;
            spell_card += 0x24;
        } while ((int32_t)place_index < PLACE_SPELL + 5);
    }
    CALL(Trigger_Hold);
    CALL(Field_CountSolemnWishes, player);
    if (!removed_spell) {
        CALL(Trigger_Post, Duel_Phase & 1, 0x1b, places);
    }
    CALL(Trigger_Release);
}

GAME_FN(0x578b60, CDECLCALL, uint32_t, Player_Draw, (uint32_t player, uint32_t count)) {
    return CALL(Player_DrawCards, player, count, 0);
}

/* sends the top cards of a deck to the banished pile */
GAME_FN(0x578b80, CDECLCALL, uint32_t, Deck_BanishTop, (uint32_t player, uint32_t count)) {
    return CALL(Event_Post, EVENT_OF(player, EVENT_DISCARD_DECK), count, 1, 0);
}

/* Discards cards from the top of a deck; with Dark Magician of Chaos on the table they are banished instead. */
GAME_FN(0x578bb0, CDECLCALL, void, Deck_DiscardTop, (uint32_t player, uint32_t wanted, uint32_t to_grave)) {
    Player *self = PLAYER_OF(player);
    int32_t count = (int32_t)wanted;
    if (count >= self->deck_count) {
        count = self->deck_count;
    }
    if (CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS) != 0) {
        CALL(Deck_BanishTop, player, (uint32_t)count);
        return;
    }
    CALL(Event_Post, EVENT_OF(player, EVENT_DISCARD_DECK), (uint32_t)count, 0, to_grave);
    int32_t other_count = 0;
    Card *card = self->deck;
    for (int32_t i = 0; i < count; i++) {
        other_count += card->owner ^ player;
        uint16_t kind = (uint16_t)CALL(Card_Kind, card->word & 0xfff);
        if (kind == KIND_SWORD_OF_DEEP_SEATED || kind == KIND_BEAST_OF_GILFER
            || kind == KIND_WINGED_SAGE_FALCOS || (kind == KIND_WULF_LIGHTSWORN_BEAST && to_grave != 0)) {
            uint32_t word = card->word;
            CALL(Effect_Queue, (word & 0xfff) | (player << 31) | 0x3a4e0000, Card_Serial(word), 0);
        }
        card++;
    }
    count -= other_count;
    CALL(Field_CountCoffinSeller, player, (uint32_t)count);
    CALL(Field_CountCoffinSeller, 1 - player, (uint32_t)other_count);
    CALL(Trigger_Post, DUEL.phase.player, 0x1d, 0);
}

/* Sends the cards of one kind from the player's deck, and then from his fusion pile, to the
 * graveyard; unless `all`, only the first one. While Dark Magician of Chaos is active anywhere
 * on the table, Deck_BanishKind banishes them instead. */
GAME_FN(0x578d00, CDECLCALL, void, Deck_SendKindToGrave,
        (uint32_t player, uint32_t kind, uint32_t all, uint32_t how))
{
    uint32_t player_offset;
    uint32_t sent = 0;
    uint32_t index;
    uint32_t *entry_slot;

    if (CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS) != 0) {
        CALL(Deck_BanishKind, player, kind, all, how);
        return;
    }

    /* the original reuses its first argument slot as a scratch pointer to the entry being looked at */
    entry_slot = (uint32_t *)((uint8_t *)guest_frame() + 0x10);
    player_offset = (player & 1) * sizeof(Player);

    index = 0;
    if ((GAME_VAR(uint16_t, ADDR(Player_HandCount) + player_offset) & 0xff00) != 0) {
        uint32_t deck = ADDR(Player_Deck) + player_offset;
        index = 0;
        *entry_slot = deck;
        for (;;) {
            uint32_t entry_addr = deck + index * 4;
            uint32_t id = GAME_VAR(uint16_t, entry_addr) & 0xfff;
            uint32_t card_id = CALL(Card_FromKind, kind);
            if (CALL(Card_SameName, id, card_id, kind) != 0) {
                uint32_t entry = GAME_VAR(uint32_t, entry_addr);
                if ((((entry >> 12) & 1) ^ player) == 0) {
                    if (all == 0 && sent != 0)
                        break;
                    sent++;
                    {
                        uint32_t again = GAME_VAR(uint32_t, entry_addr);
                        uint32_t side = player & 1;
                        uint32_t how_flag = (how != 0);
                        uint32_t serial = (uint8_t)(((uint8_t)((again >> 24) & 0x7f) << 1) + (uint8_t)((entry >> 12) & 1));
                        uint32_t from = (serial << 8) | side | (PLACE_DECK << 1);
                        uint32_t to = side | 0x11c;
                        uint32_t kind_low = kind & 0xffff;
                        CALL(Event_Post, EVENT_MOVE_CARD, from, to, how_flag);
                        if (kind_low == KIND_SWORD_OF_DEEP_SEATED || kind_low == KIND_WINGED_SAGE_FALCOS ||
                            kind_low == KIND_BEAST_OF_GILFER ||
                            (kind_low == KIND_WULF_LIGHTSWORN_BEAST && how != 0)) {
                            uint32_t recheck = GAME_VAR(uint32_t, entry_addr);
                            uint32_t queue_serial = ((recheck >> 12) & 1) + ((recheck >> 24) & 0x7f) * 2;
                            uint32_t queue_id = CALL(Card_FromKind, kind, queue_serial, 0);
                            uint32_t queued = (queue_id & 0xffff) | (player << 31) | 0x3a4e0000;
                            CALL(Effect_Queue, queued, queue_serial, 0);
                        }
                    }
                }
            }
            index++;
            *entry_slot = deck + index * 4;
            {
                uint32_t deck_count = GAME_VAR(uint16_t, ADDR(Player_HandCount) + player_offset);
                if (index >= (deck_count >> 8))
                    break;
            }
        }
    }

    index = 0;
    if ((GAME_VAR(uint16_t, ADDR(Player_GraveCount) + player_offset) & 0xff00) != 0) {
        uint32_t fusion = ADDR(Player_Fusion) + player_offset;
        index = 0;
        *entry_slot = fusion;
        for (;;) {
            uint32_t entry_addr = fusion + index * 4;
            uint32_t id = GAME_VAR(uint16_t, entry_addr) & 0xfff;
            uint32_t card_id = CALL(Card_FromKind, kind);
            if (CALL(Card_SameName, id, card_id, kind) != 0) {
                if (all == 0 && sent != 0)
                    break;
                sent++;
                {
                    uint32_t entry = GAME_VAR(uint32_t, entry_addr);
                    uint32_t side = player & 1;
                    uint32_t how_flag = (how != 0);
                    uint32_t serial = (uint8_t)(((uint8_t)((entry >> 24) & 0x7f) << 1) + (uint8_t)((entry >> 12) & 1));
                    uint32_t from = (serial << 8) | side | (PLACE_FUSION << 1);
                    uint32_t to = (how & 0xffff0000) | side | 0x11c;
                    uint32_t kind_low = kind & 0xffff;
                    CALL(Event_Post, EVENT_MOVE_CARD, from, to, how_flag);
                    if (kind_low == KIND_SWORD_OF_DEEP_SEATED || kind_low == KIND_WINGED_SAGE_FALCOS ||
                        kind_low == KIND_BEAST_OF_GILFER ||
                        (kind_low == KIND_WULF_LIGHTSWORN_BEAST && how != 0)) {
                        uint32_t recheck = GAME_VAR(uint32_t, entry_addr);
                        uint32_t queue_serial = ((recheck >> 12) & 1) + ((recheck >> 24) & 0x7f) * 2;
                        uint32_t queue_id = CALL(Card_FromKind, kind, queue_serial, 0);
                        uint32_t queued = (queue_id & 0xffff) | (player << 31) | 0x3a4e0000;
                        CALL(Effect_Queue, queued, queue_serial, 0);
                    }
                }
            }
            index++;
            *entry_slot = fusion + index * 4;
            {
                uint32_t fusion_count = GAME_VAR(uint16_t, ADDR(Player_GraveCount) + player_offset);
                if (index >= (fusion_count >> 8))
                    break;
            }
        }
    }

    CALL(Field_CountCoffinSeller, player, sent);
    {
        uint32_t turn_player = Duel_Phase & 1;
        CALL(Trigger_Post, turn_player, 0x1d, 0, player, sent);
    }
}

/* Banishes every card of a kind from the deck and the fusion pile. */
GAME_FN(0x579020, CDECLCALL, void, Deck_BanishKind,
        (uint32_t player, uint32_t kind, uint32_t all, uint32_t how)) {
    uint32_t off = (player & 1) * 0xd44;
    uint8_t *base = (uint8_t *)ADDR(Player_HandCount);
    int found = 0;
    int i;

    if ((*(uint16_t *)(base + off) & 0xff00) != 0) {
        uint32_t *card = (uint32_t *)(ADDR(Player_Deck) + off);
        int count = *(uint16_t *)(base + off) >> 8;
        for (i = 0; i < count; i++, card++) {
            uint32_t id = CALL(Card_FromKind, kind);
            if (CALL(Card_SameName, *card & 0xfff, id) != 0) {
                if (all == 0 && found != 0) break;
                found++;
                uint32_t word = *card;
                uint32_t owner = (word >> 12) & 1;
                uint32_t serial = ((word >> 24) & 0x7f) * 2 + owner;
                uint32_t from = ((serial & 0xff) << 8) | ((player & 1) | (PLACE_DECK << 1));
                CALL(Event_Post, EVENT_MOVE_CARD, from,
                     owner | (PLACE_BANISHED << 1) | 0x100, how != 0);
            }
        }
    }

    if ((*(uint16_t *)(base + off + 2) & 0xff00) != 0) {
        uint32_t *card = (uint32_t *)(ADDR(Player_Fusion) + off);
        int count = *(uint16_t *)(base + off + 2) >> 8;
        for (i = 0; i < count; i++, card++) {
            uint32_t id = CALL(Card_FromKind, kind);
            if (CALL(Card_SameName, *card & 0xfff, id) != 0) {
                if (all == 0 && found != 0) return;
                found++;
                uint32_t word = *card;
                uint32_t owner = (word >> 12) & 1;
                uint32_t serial = ((word >> 24) & 0x7f) * 2 + owner;
                uint32_t from = ((serial & 0xff) << 8) | ((player & 1) | (PLACE_FUSION << 1));
                CALL(Event_Post, EVENT_MOVE_CARD, from,
                     owner | (PLACE_BANISHED << 1) | 0x100, how != 0);
            }
        }
    }
}

/* Summons the first card of the kind from the player's deck, face up. */
GAME_FN(0x5791d0, CDECLCALL, uint32_t, Deck_SummonKind, (uint32_t player, uint32_t kind, uint32_t copy))
{
    uint32_t side = player & 1;
    uint32_t off = side * 0xd44;
    uint32_t card = ADDR(Player_Deck) + off;
    /* the word at Player_HandCount holds hand_count and deck_count */
    uint32_t counts = (uint32_t)*(volatile uint16_t *)(ADDR(Player_HandCount) + off);
    int32_t i = 0;

    if ((counts & 0xff00) == 0) {
        return 0;
    }

    for (;;) {
        uint32_t wanted = CALL(Card_FromKind, kind);
        uint32_t id = (uint32_t)*(volatile uint16_t *)card & 0xfff;
        if (CALL(Card_SameName, id, wanted) != 0) {
            uint32_t word = *(volatile uint32_t *)card;
            uint32_t serial = ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2;
            CALL(Event_PutOnField, player, PLACE_DECK, serial, player, copy, 1, 0);
            return 1;
        }
        counts = (uint32_t)*(volatile uint16_t *)(ADDR(Player_HandCount) + off);
        i = i + 1;
        card = card + 4;
        if (!(i < (int32_t)(counts >> 8))) {
            return 0;
        }
    }
}

/* puts the picked cards, at most five, on top of the deck */
GAME_FN(0x5792a0, CDECLCALL, void, Deck_PutPickedOnTop, (uint32_t player)) {
    int32_t picked = (int32_t)CALL(Selection_GetCount);
    int32_t count;
    if (picked > 5) {
        count = 5;
    } else {
        count = (int32_t)CALL(Selection_GetCount);
    }
    int32_t last = count - 1;
    if (last < 0) {
        return;
    }
    uint32_t number = ((player != 0) ? 0x8000u : 0u) | EVENT_BRING_TO_DECK_TOP;
    int32_t entry = last + 1;
    int32_t left = entry;
    do {
        uint32_t word = *(uint32_t *)CALL(Selection_GetEntryByNumber, (uint32_t)entry);
        uint32_t high = (word >> 24) & 0x7f;
        uint32_t word2 = *(uint32_t *)CALL(Selection_GetEntryByNumber, (uint32_t)entry);
        uint32_t serial = ((word2 >> 12) & 1) + high * 2;
        CALL(Event_Post, number, PLACE_DECK, serial, 0);
        entry--;
        left--;
    } while (left != 0);
}

/* destroys a hand card, through the pile code */
GAME_FN(0x579310, CDECLCALL, uint32_t, Hand_DestroyCard, (uint32_t player, uint32_t which, uint32_t a3, uint32_t a4)) {
    return CALL(Pile_DestroyCard, player, PLACE_HAND, which, a3, a4);
}

/* a card from a hand or a pile is destroyed: the table is told, cards that react to that act,
 * and the trigger that lets others answer is posted */
GAME_FN(0x579330, CDECLCALL, uint32_t, Pile_DestroyCard,
        (uint32_t player, uint32_t place, uint32_t index, Card *card, uint32_t cause))
{
    uint32_t card_id;
    int32_t magician_count;
    uint32_t banished;
    uint32_t not_token;
    uint32_t kind;

    card_id = (uint32_t)(*(volatile uint16_t *)card) & 0xfffu;   /* card->id */

    /* with Dark Magician of Chaos on the table the card never reaches the graveyard */
    magician_count = (int32_t)CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS);
    banished = (magician_count > 0) ? 1u : 0u;

    if (banished) {
        not_token = 0u;
    } else {
        uint32_t token_kind = CALL(Card_Kind, card_id) & 0xffffu;
        if (token_kind < KIND_INSECT_MONSTER_TOKEN) {
            not_token = 1u;
        } else {
            token_kind = CALL(Card_Kind, card_id) & 0xffffu;
            not_token = (token_kind <= KIND_SLIME_TOKEN) ? 0u : 1u;
        }
    }

    {
        uint32_t how_left = (cause != 0) ? 3u : 2u;
        uint32_t event_id = ((player != 0) ? 0x8000u : 0u) | EVENT_DESTROY;
        uint32_t spot = ((place & 0xffu) << 8) | (index & 0xffu);
        uint32_t destination = banished ? 0x10u : 1u;
        CALL(Event_Post, event_id, spot, destination, how_left);
    }

    if (not_token) {
        uint32_t word = *(volatile uint32_t *)card;
        CALL(Field_CountCoffinSeller, (word >> 12) & 1u, 1u);
    }

    kind = CALL(Card_Kind, card_id) & 0xffffu;

    if (kind > KIND_SWORD_OF_DEEP_SEATED) {
        if (kind == KIND_BEAST_OF_GILFER) goto unless_banished;
        if (kind != KIND_DARK_NECROFEAR) goto post_trigger;
        /* Dark Necrofear: when its owner's true copy is destroyed by an effect, it comes back as a mark */
        {
            uint32_t word = *(volatile uint32_t *)card;
            uint32_t owner = (word >> 12) & 1u;
            if (player != owner) goto post_trigger;
            if (!not_token) goto post_trigger;
            if (cause == 0u) goto post_trigger;
            if (CALL(Card_IsProhibited, card_id & 0xffffu, owner + ((word >> 24) & 0x7fu) * 2u) != 0) goto post_trigger;
        }
        {
            uint32_t word = *(volatile uint32_t *)card;
            uint32_t shown_id = *(volatile uint16_t *)card & 0xfffu;
            uint32_t serial = Card_Serial(word);
            CALL(Event_ShowEffectAt, player, PLACE_GRAVE, shown_id, serial);
        }
        {
            uint32_t word = *(volatile uint32_t *)card;
            uint32_t shown_id = *(volatile uint16_t *)card & 0xfffu;
            uint32_t mark_value = Card_Serial(word) & 0xffu;
            CALL(Player_AddMark, player, shown_id, (mark_value << 8) | LINK_MARK);
        }
        goto post_trigger;
    }

    if (kind == KIND_SWORD_OF_DEEP_SEATED || kind == KIND_WINGED_SAGE_FALCOS) goto unless_banished;

    /* Wulf: only when it is destroyed while it lies in the deck */
    if (kind == KIND_WULF_LIGHTSWORN_BEAST) {
        if (!banished && cause != 0u && place == PLACE_DECK) goto queue_effect;
        goto post_trigger;
    }

    if (kind != KIND_TOON_WORLD) goto post_trigger;

    /* Toon World takes every face-up toon on the table with it */
    {
        volatile uint32_t *pass_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x1c);
        volatile uint32_t *flags_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x20);
        uint32_t pass = 0u;
        *pass_slot = 0u;
        for (;;) {
            uint32_t toon_player = (pass == 0u) ? player : (1u - player);
            uint32_t base = (toon_player & 1u) * sizeof(Player);
            uint32_t flag_addr = ADDR(Place_Flags) + base + pass * sizeof(Place);
            int32_t monster;
            *flags_slot = flag_addr;
            for (monster = 0; monster < 5; monster++) {
                uint32_t word_addr = ADDR(Place_Card) + base + (uint32_t)monster * sizeof(Place);
                uint32_t flagp = *flags_slot;
                uint16_t word_low = *(volatile uint16_t *)(uintptr_t)word_addr;
                uint32_t toon_id = (uint32_t)word_low & 0xfffu;
                if ((*(volatile uint8_t *)(uintptr_t)flagp & 2u) != 0) {
                    if (CALL(Card_IsToon, toon_id) != 0) {
                        uint32_t word = *(volatile uint32_t *)(uintptr_t)word_addr;
                        uint32_t serial = Card_Serial(word);
                        if (CALL(Card_IsProhibited, toon_id, serial) == 0) {
                            CALL(Place_Destroy, toon_player, (uint32_t)monster, cause, 0u);
                        }
                    }
                }
            }
            pass = *pass_slot;
            pass = pass + 1u;
            *pass_slot = pass;
            if (!((int32_t)pass < 2)) break;
        }
    }
    goto post_trigger;

unless_banished:
    if (banished) goto post_trigger;

queue_effect:
    /* the card's own lasting effect answers from the graveyard, packed the way Effect_Queue takes it */
    {
        uint32_t word = *(volatile uint32_t *)card;
        uint32_t packed = ((word & 0xfffff7c9u) << 19) | (card_id & 0xffffu) | 0x3e4e0000u;
        uint32_t serial = Card_Serial(word);
        CALL(Effect_Queue, packed, serial, 0u);
    }

post_trigger:
    {
        uint32_t word = *(volatile uint32_t *)card;
        uint32_t serial = (((word >> 12) & 1u) + ((word >> 24) & 0x7fu) * 2u) & 0xffffu;
        uint32_t turn_player = (uint32_t)Duel_Phase & 1u;
        uint32_t by_effect = ((int32_t)cause > 0) ? 1u : 0u;
        return (uint32_t)CALL(Trigger_Post, turn_player, TRIGGER_HAND_TO_GRAVE, serial | (by_effect << 16));
    }
}

/* destroys the card lying at an index of a player's deck */
GAME_FN(0x579660, CDECLCALL, uint32_t, Deck_DestroyCard, (uint32_t player, uint32_t index, uint32_t cause)) {
    uint32_t card = CALL(Card_At, player, PLACE_DECK, index);
    return CALL(Pile_DestroyCard, player, PLACE_DECK, index, card, cause);
}

GAME_FN(0x579690, CDECLCALL, uint32_t, Fusion_DestroyCard, (uint32_t player, uint32_t idx, uint32_t extra)) {
    Card *card = (Card *)CALL(Card_At, player, PLACE_FUSION, idx);
    return CALL(Pile_DestroyCard, player, PLACE_FUSION, idx, card, extra);
}

/* puts it on the field and pays Chain Energy */
GAME_FN(0x5796c0, CDECLCALL, uint32_t, Hand_ActivateSpell, (uint32_t side, int32_t idx, uint32_t extra)) {
    uint32_t zone = CALL(Field_FindFreeSpellZone, side);
    uint32_t card = PLAYER_OF(side)->hand[idx].id;
    if ((uint16_t)CALL(Card_Type, card) == TYPE_SPELL && (uint16_t)CALL(Card_SpellIcon, card) == 2) {
        if (PLACE_OF(side, PLACE_FIELD)->card.id) {
            CALL(Place_Destroy, side, PLACE_FIELD, 0, card);
        }
        zone = PLACE_FIELD;
    }
    CALL(Player_PayChainEnergy, side);
    uint32_t ex = extra & 0xff;
    uint32_t packed = ((zone & 0xff) << 8) | (idx & 0xff);
    uint32_t kind = CALL(Card_Kind, card, packed, ex);
    CALL(Event_Post, EVENT_OF(side, EVENT_HAND_TO_SPELL), kind, packed, ex);
    return zone;
}
