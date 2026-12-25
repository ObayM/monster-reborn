/* Hand, deck, fusion deck, graveyard and banished cards */
#include "../types/duel.h"

/* finds a card by its number among the cards of the duel */
GAME_FN(0x568ad0, CDECLCALL, int, Grave_FindCopy, (uint32_t player, int32_t serial)) {
    Player *self = PLAYER_OF(player);
    uint8_t count = self->grave_count;

    if (count == 0) {
        return -1;
    }
    for (uint32_t i = 0; i < count; i++) {
        if (Card_Serial(self->grave[i].word) == (uint32_t)serial) {
            return (int)i;
        }
    }
    return -1;
}

/* the index of a card with this serial number in a player's hand, or -1 */
GAME_FN(0x568b30, CDECLCALL, int, Hand_FindSerial, (uint32_t player, int32_t serial)) {
    Player *self = PLAYER_OF(player);
    uint8_t count = self->hand_count;

    if (count == 0) {
        return -1;
    }
    for (uint32_t i = 0; i < count; i++) {
        if (Card_Serial(self->hand[i].word) == (uint32_t)serial) {
            return (int)i;
        }
    }
    return -1;
}

/* puts a card on top of a player's deck, shifting the others down */
GAME_FN(0x568c00, CDECLCALL, uint32_t, Deck_AddOnTop, (uint32_t player, uint32_t *card)) {
    uint32_t side = player & 1;
    /* the word at Player_HandCount holds hand_count in its low byte and deck_count in its high
     * byte; one Player is 0x6a2 uint16s, and 0x351 uint32s, apart */
    uint16_t *counts = &GAME_VAR(uint16_t, ADDR(Player_HandCount)) + side * 0x6a2;
    uint32_t *deck = &Player_Deck + side * 0x351;
    uint32_t count = (uint32_t)*counts >> 8;

    if (count != 0) {
        uint32_t i = count;
        do {
            CALL(Card_Copy, (uint32_t)(deck + i), (uint32_t)(deck + i - 1));
            i--;
        } while (i != 0);
    }

    /* adding 0x100 to the word counts the deck up without touching the hand count */
    uint32_t word = *counts;
    *counts = (uint16_t)(((word & 0xff00) + 0x100) ^ (word & 0xff));

    return CALL(Card_Copy, (uint32_t)deck, (uint32_t)card);
}

/* puts a card at the bottom of a player's deck, returns how many cards the player holds in hand */
GAME_FN(0x568ca0, CDECLCALL, uint32_t, Deck_AddAtBottom, (uint32_t player, uint32_t *card)) {
    uint32_t side = player & 1u;
    /* the hand and deck counts sit together in one word: hand in the low byte, deck in the high one */
    volatile uint16_t *counts = (volatile uint16_t *)(ADDR(Player_HandCount) + side * 0xd44u);
    uint32_t deck_count = (uint32_t)(*counts >> 8);
    uint32_t *dest = (uint32_t *)(ADDR(Player_Deck) + side * 0xd44u + deck_count * 4u);

    (void)CALL(Card_Copy, dest, card);

    uint32_t word = (uint32_t)*counts;
    uint32_t updated = (((word & 0xff00u) + 0x100u) ^ (word & 0xffu)) & 0xffffu;
    *counts = (uint16_t)updated;
    return word & 0xffu;
}

/* adds a card to a player's fusion pile. The graveyard and fusion counts of a player sit together in one
 * word: the low byte (the graveyard count) comes back, the high byte (how full the fusion pile is) counts up */
GAME_FN(0x568d10, CDECLCALL, uint32_t, Fusion_AddCard, (uint32_t player, uint32_t *card)) {
    uint32_t side = player & 1u;
    uint16_t *counts = (uint16_t *)(ADDR(Player_GraveCount) + side * 0xd44u);
    uint32_t word = *counts;
    uint32_t dest = ADDR(Player_Fusion) + side * 0xd44u + (word >> 8) * 4u;

    CALL(Card_Copy, dest, card);

    word = *counts;
    *counts = (uint16_t)(((word & 0xff00u) + 0x100u) ^ (word & 0xffu));
    return word & 0xffu;
}

/* shuffles a player's deck; in old versions the computer also cheats its Exodia pieces near the top */
GAME_FN(0x568d80, CDECLCALL, void, Deck_Shuffle, (uint32_t player, int32_t times)) {
    uint32_t seat = player & 1;
    uint32_t counts = ADDR(Player_HandCount) + seat * 0xd44;
    uint32_t deck = ADDR(Player_Deck) + seat * 0x351 * 4;

    if (GAME_VAR(uint8_t, counts + 1) == 0)
        return;

    if ((int32_t)CALL(Duel_GetVersion) <= 0x3e8) {
        int32_t swaps = (int32_t)((uint32_t)(GAME_VAR(uint16_t, counts) >> 8) * (uint32_t)times);
        while (swaps > 0) {
            uint32_t a = CALL(Rand_Range, (uint32_t)(GAME_VAR(uint16_t, counts) >> 8));
            uint32_t b = CALL(Rand_Range, (uint32_t)(GAME_VAR(uint16_t, counts) >> 8));
            CALL(Card_Swap, deck + a * 4, deck + b * 4);
            swaps--;
        }
        if (IS_COMPUTER(player)) {
            CALL(Deck_PutNearTop, 1, KIND_RIGHT_LEG_OF_THE_FORBIDDEN_ONE, 0x14);
            CALL(Deck_PutNearTop, 1, KIND_LEFT_LEG_OF_THE_FORBIDDEN_ONE, 0x14);
            CALL(Deck_PutNearTop, 1, KIND_RIGHT_ARM_OF_THE_FORBIDDEN_ONE, 0x14);
            CALL(Deck_PutNearTop, 1, KIND_LEFT_ARM_OF_THE_FORBIDDEN_ONE, 0x14);
            CALL(Deck_PutNearTop, 1, KIND_EXODIA_THE_FORBIDDEN_ONE, 0x14);
        }
    } else {
        uint32_t count = (uint32_t)(GAME_VAR(uint16_t, counts) >> 8);
        if ((int32_t)(count - 1) < 0)
            return;
        uint32_t card = deck + (count - 1) * 4;
        uint32_t limit = count;
        uint32_t left = count;
        do {
            uint32_t r = CALL(Rand_Range, limit);
            CALL(Card_Swap, card, deck + r * 4);
            card -= 4;
            limit--;
            left--;
        } while (left != 0);
    }
}

/* swaps the first card of this kind with one of the first limit cards */
GAME_FN(0x568ed0, CDECLCALL, void, Deck_PutNearTop, (uint32_t player, uint32_t kind, uint32_t limit)) {
    Player *self = PLAYER_OF(player);
    /* read as a word like the original does: the high byte is deck_count */
    uint16_t *counts = (uint16_t *)&self->hand_count;

    if ((*counts & 0xff00) == 0)
        return;

    uint32_t found = 0;
    for (;;) {
        uint16_t word = *(uint16_t *)&self->deck[found];
        if ((uint16_t)CALL(Card_Kind, word & 0xfff) == (uint16_t)kind)
            break;
        found++;
        if (found >= self->deck_count)
            return;
    }

    uint32_t count = (*counts >> 8) & 0xff;
    limit &= 0xffff;
    if (limit > count)
        limit = count;
    uint32_t pick = CALL(Rand_Range, limit);
    CALL(Card_Swap, &self->deck[pick], &self->deck[found]);
}

/* copies the first card of the player's deck with this id into a card */
GAME_FN(0x568fa0, CDECLCALL, uint32_t, Deck_GetCard, (uint32_t player, uint32_t id, Card *into)) {
    uint32_t i = 0;
    uint32_t off = (player & 1) ? sizeof(Player) : 0;       /* the second player's data begins 0xd44 bytes further */
    uint32_t count = *(uint16_t *)(ADDR(Player_HandCount) + off) >> 8;   /* the player's deck_count */
    Card *card = (Card *)(ADDR(Player_Deck) + off);                 /* the player's deck */

    if (count != 0) {
        uint32_t target = id & 0xffff;
        do {
            if (card->id == target) {
                CALL(Card_Copy, into, card);
                return 1;
            }
            i++;
            card++;
        } while ((int32_t)i < (int32_t)count);
    }
    return 0;
}

/* takes the card at this index out of that side's deck, the cards behind it move up.
 * The counts sit together in one word: the hand count in the low byte, the deck count
 * in the high one, so both are read and written back together. */
GAME_FN(0x569010, CDECLCALL, uint32_t, Deck_TakeAt, (uint32_t side, int32_t index, uint32_t out)) {
    uint32_t which = side & 1;
    uint16_t *counts = (uint16_t *)(ADDR(Player_HandCount) + which * 0xd44);
    uint32_t word;
    uint16_t new_counts;

    if (index >= (int32_t)(*counts >> 8)) {
        return 0;
    }
    /* 0x351 cards of 4 bytes: one player's whole block, so this is that deck's entry */
    uint32_t *card = (uint32_t *)(ADDR(Player_Deck) + (index + which * 0x351) * 4);
    CALL(Card_Copy, out, card);
    word = *counts;
    new_counts = (uint16_t)(((~word) & 0xff) ^ ((word & 0xff00) - 1));
    *counts = new_counts;
    int32_t i = index;
    if (i < (int32_t)(new_counts >> 8)) {
        do {
            CALL(Card_Copy, card, card + 1);
            i++;
            card++;
        } while (i < (int32_t)(*counts >> 8));
    }
    return 1;
}

/* takes the first matching card out of the deck and closes the gap behind it */
GAME_FN(0x5690d0, CDECLCALL, uint32_t, Deck_RemoveCard, (uint32_t player, Card *wanted)) {
    uint32_t offset = (player & 1) * 0xd44;
    uint16_t *counts = (uint16_t *)(ADDR(Player_HandCount) + offset);    /* hand_count and deck_count as one word */
    Card *deck = (Card *)(ADDR(Player_Deck) + offset);

    if ((*counts & 0xff00) == 0)
        return 0;

    int32_t index = 0;
    for (;;) {
        uint32_t version = CALL(Duel_GetVersion);
        int found;
        if ((int32_t)version <= 0x3e8)
            found = ((deck[index].word ^ wanted->word) & 0xfff) == 0;
        else
            found = deck[index].word == wanted->word;

        if (found) {
            /* leaves hand_count, the low byte, alone and takes one off deck_count, the high byte */
            uint32_t old_counts = *counts;
            uint32_t new_counts = (~(uint32_t)old_counts & 0xff) ^ ((old_counts & 0xff00) - 1);
            *counts = (uint16_t)new_counts;
            int32_t deck_count = (int32_t)((new_counts & 0xffff) >> 8);

            if (index < deck_count) {
                int32_t i = index;
                Card *card = deck + index;
                while (i < deck_count) {
                    CALL(Card_Copy, card, card + 1);
                    i++;
                    card++;
                    deck_count = (int32_t)(((uint32_t)*counts & 0xffff) >> 8);
                }
            }
            return 1;
        }

        index++;
        if (!(index < (int32_t)((uint32_t)*counts >> 8)))
            return 0;
    }
}

GAME_FN(0x5691d0, CDECLCALL, void, Deck_DrawToHand, (uint32_t player)) {
    uint32_t card = player;
    if (CALL(Deck_TakeAt, player, 0, &card) != 0) {
        CALL(Hand_AddCard, player, &card);
    }
}

/* takes one card out of a player's fusion pile and closes the gap behind it */
GAME_FN(0x569200, CDECLCALL, uint32_t, Fusion_RemoveCard, (uint32_t player, Card *card)) {
    uint32_t side = player & 1;
    uint32_t off = side * 0xd44;
    uint32_t i = 0;

    if ((*(uint16_t *)(ADDR(Player_GraveCount) + off) & 0xff00) == 0)
        return 0;

    for (;;) {
        uint32_t version = CALL(Duel_GetVersion);
        uint32_t word = *(uint32_t *)(ADDR(Player_Fusion) + off + i * 4);
        int match;

        if ((int32_t)version <= 1000)
            match = ((word ^ card->word) & 0xfff) == 0;
        else
            match = word == card->word;

        if (match) {
            uint32_t counts = *(uint16_t *)(ADDR(Player_GraveCount) + off);
            uint32_t after = (counts - 0x100) & 0xffff;

            *(uint16_t *)(ADDR(Player_GraveCount) + off) = (uint16_t)after;

            after >>= 8;
            uint32_t j = i;
            if ((int32_t)j < (int32_t)after) {
                uint32_t spot = ADDR(Player_Fusion) + off + j * 4;
                do {
                    CALL(Card_Copy, spot, spot + 4);
                    j++;
                    spot += 4;
                    after = (*(uint16_t *)(ADDR(Player_GraveCount) + off)) >> 8;
                } while ((int32_t)j < (int32_t)after);
            }
            return 1;
        }

        i++;
        uint32_t count = (*(uint16_t *)(ADDR(Player_GraveCount) + off)) >> 8;
        if ((int32_t)i >= (int32_t)count)
            return 0;
    }
}

/* how many cards of one kind a player still has in the deck */
GAME_FN(0x569300, CDECLCALL, uint32_t, Deck_CountKind, (uint32_t player, uint32_t kind)) {
    uint32_t offset = (player & 1) * 0xd44;
    /* the word over hand_count: the high byte is the deck's card count */
    uint16_t header = *(uint16_t *)(ADDR(Player_HandCount) + offset);
    uint32_t count = 0;
    if ((header & 0xff00) != 0) {
        uint32_t deck = ADDR(Player_Deck) + offset;
        uint32_t i = 0;
        do {
            uint32_t id = *(uint16_t *)deck & 0xfff;
            if ((uint16_t)CALL(Card_Kind, id) == (uint16_t)kind)
                count++;
            i++;
            deck += 4;
        } while ((int32_t)i < (int32_t)(*(uint16_t *)(ADDR(Player_HandCount) + offset) >> 8));
    }
    return count;
}

/* copies a deck list onto the table and counts the cards it put there */
static uint32_t Deck_LoadList(uint32_t owner, uint16_t *list, uint16_t *list_count,
                              Card *cards, uint16_t *counts, uint32_t serial)
{
    *counts &= 0x00ff;
    uint16_t *entry = list;
    Card *card = cards;
    for (uint32_t i = 0; (int32_t)i < (int32_t)*list_count; i++) {
        card->id = *entry;
        card->owner = owner;
        if ((int32_t)CALL(Duel_GetVersion) > 1000) {
            card->copy = serial & 0x7f;
            serial++;
        }
        entry++;
        *counts = (uint16_t)(((*counts & 0xff00u) + 0x100u) ^ (*counts & 0xffu));
        card++;
    }
    return serial;
}

/* fills the deck and the fusion deck at the start of a duel */
GAME_FN(0x569380, CDECLCALL, void, Deck_PutAllCards, (uint32_t player)) {
    /* the two players' deck lists sit 0xe2 bytes apart */
    uint32_t list_offset = (player == (~Duel_Seats & 1)) ? 0xe2 : 0;
    uint16_t *main_list = (uint16_t *)(ADDR(Deck_Main) + list_offset);
    uint16_t *fusion_list = (uint16_t *)(ADDR(Deck_Fusion) + list_offset);
    uint16_t *main_count = (uint16_t *)(ADDR(Deck_MainCount) + list_offset);
    uint16_t *fusion_count = (uint16_t *)(ADDR(Deck_FusionCount) + list_offset);

    CALL(MemZero, PLAYERS[player].deck, 0x140);
    uint32_t serial = Deck_LoadList(player & 1, main_list, main_count,
                                    PLAYER_OF(player)->deck, (uint16_t *)&PLAYER_OF(player)->hand_count, 1);
    serial = Deck_LoadList(player & 1, fusion_list, fusion_count,
                           PLAYER_OF(player)->fusion, (uint16_t *)&PLAYER_OF(player)->grave_count, serial);
    PLAYERS[player].unknown2 = (uint16_t)serial;
}

/* Token cards (Insect Monster to Slime, kinds 0x780 to 0x783) never reach the graveyard */
GAME_FN(0x56c590, CDECLCALL, void, Grave_AddCard, (uint32_t *card_word)) {
    Card card;
    card.word = *card_word;
    if (card.id == 0)
        return;

    Player *player = PLAYER_OF(card.owner);
    Card *slot = &player->grave[player->grave_count];
    if ((uint16_t)CALL(Card_Kind, card.id) < KIND_INSECT_MONSTER_TOKEN ||
        (uint16_t)CALL(Card_Kind, *card_word & 0xfff) > KIND_SLIME_TOKEN) {
        CALL(Card_Copy, slot, card_word);
        /* the byte above the count belongs to the next field and goes back unchanged */
        uint16_t counts = *(uint16_t *)&player->grave_count;
        *(uint16_t *)&player->grave_count = (uint16_t)((counts & 0xff00) | ((counts + 1) & 0xff));
    }
}

/* Token cards (Insect Monster to Slime, kinds 0x780 to 0x783) never get banished */
GAME_FN(0x56c640, CDECLCALL, void, Banished_AddCard, (uint32_t *card_word, uint32_t how)) {
    Card card;
    card.word = *card_word;
    if (card.id == 0)
        return;

    Player *player = PLAYER_OF(card.owner);
    Card *slot = &player->banished[player->banished_count];
    uint16_t *how_slot = &player->banished_how[player->banished_count];
    if ((uint16_t)CALL(Card_Kind, card.id) >= KIND_INSECT_MONSTER_TOKEN &&
        (uint16_t)CALL(Card_Kind, *card_word & 0xfff) <= KIND_SLIME_TOKEN)
        return;

    CALL(Card_Copy, slot, card_word);
    *how_slot = (uint16_t)how;
    /* the byte above the count belongs to the next field and goes back unchanged */
    uint16_t counts = *(uint16_t *)&player->banished_count;
    *(uint16_t *)&player->banished_count = (uint16_t)((counts & 0xff00) | ((counts + 1) & 0xff));
}

GAME_FN(0x56c720, CDECLCALL, uint32_t, Grave_RemoveAt, (uint32_t selector, int32_t index)) {
    Player *player = PLAYER_OF(selector);
    uint16_t counts = *(uint16_t *)&player->grave_count;
    if (index >= (int32_t)player->grave_count)
        return 0;

    /* the byte above the count belongs to the next field and goes back unchanged */
    uint16_t remaining = (uint16_t)((counts & 0xff00) | ((counts - 1) & 0xff));
    *(uint16_t *)&player->grave_count = remaining;
    if (index >= (int32_t)(remaining & 0xff))
        return 1;

    /* close the gap; the count is read again after every copy */
    for (int32_t i = index; i < (int32_t)player->grave_count; i++)
        CALL(Card_Copy, &player->grave[i], &player->grave[i + 1]);
    return 1;
}

/* takes the card at the given position out of the graveyard and shifts the ones behind it down */
GAME_FN(0x56c7c0, CDECLCALL, uint32_t, Grave_TakeAt, (uint32_t player, int32_t index, uint32_t *out)) {
    uint32_t owner = player & 1u;
    uint8_t *count_ptr = (uint8_t *)(ADDR(Player_GraveCount) + owner * 0xd44u);
    uint32_t count = (uint32_t)*count_ptr;

    if (index >= (int32_t)count) {
        return 0;
    }

    uint32_t entry_addr = ADDR(Player_Grave) + owner * 0xd44u + 4u * (uint32_t)index;
    CALL(Card_Copy, out, (uint32_t *)entry_addr);

    /* the word holds the grave and the fusion count: only the grave byte is counted down */
    uint16_t old_counts = *(uint16_t *)count_ptr;
    uint32_t grave_byte = (uint32_t)(uint8_t)old_counts;
    uint32_t delta = ((grave_byte - 1u) & 0xffu) ^ grave_byte;
    uint16_t new_counts = (uint16_t)((uint32_t)old_counts ^ delta);
    *(uint16_t *)count_ptr = new_counts;
    uint32_t remaining = (uint32_t)(uint8_t)new_counts;

    if (index >= (int32_t)remaining) {
        return 1;
    }

    int32_t shift = index;
    uint32_t slot_addr = entry_addr;
    for (;;) {
        CALL(Card_Copy, (uint32_t *)slot_addr, (uint32_t *)(slot_addr + 4u));
        uint32_t count_now = (uint32_t)*count_ptr;
        shift++;
        slot_addr += 4u;
        if (!(shift < (int32_t)count_now)) {
            break;
        }
    }

    return 1;
}

/* Removes the newest matching card from the graveyard, searching from the top down.
   From a replay the whole card word must match, otherwise the picture may differ */
GAME_FN(0x56c870, CDECLCALL, uint32_t, Grave_RemoveCard, (uint32_t selector, const uint32_t *card_word)) {
    Player *player = PLAYER_OF(selector);
    int32_t index = (int32_t)player->grave_count - 1;
    if (index < 0)
        return 0;
    const uint32_t *slot = &player->grave[index].word;
    for (;;) {
        int match;
        if ((int32_t)CALL(Duel_GetVersion) > 1000)
            match = (*card_word == *slot);
        else
            match = ((*slot ^ *card_word) & 0xfff) == 0;
        if (match)
            return CALL(Grave_RemoveAt, selector, (uint32_t)index);
        index--;
        slot--;
        if (index < 0)
            return 0;
    }
}

/* Puts the named card on top of its owner's graveyard: it is swapped into the slot one past the
 * last card, then the cards above its old place are shifted down to close the gap. */
GAME_FN(0x56c910, CDECLCALL, void, Grave_BringToTop, (uint32_t player, uint32_t card)) {
    uint32_t stride = (player & 1) * 0x351;
    volatile uint8_t *count = &GAME_VAR(uint8_t, ADDR(Player_GraveCount)) + stride * 4;
    uint32_t *grave = &Player_Grave + stride;

    uint32_t count_initial = *count;
    int32_t idx = (int32_t)count_initial - 1;
    if (idx < 0)
        return;

    uint32_t wanted = card & 0xffff;
    uint32_t *scan = grave + idx;
    while ((*scan & 0xfff) != wanted) {
        idx--;
        scan--;
        if (idx < 0)
            return;
    }

    uint32_t *found = grave + idx;
    uint32_t *end = grave + count_initial;
    CALL(Card_Swap, found, end);

    int32_t j = idx;
    uint32_t count_after_swap = *count;
    uint32_t count_after_copy;
    if (j < (int32_t)count_after_swap) {
        uint32_t *cur = found;
        do {
            CALL(Card_Copy, cur, cur + 1);
            count_after_copy = *count;
            j++;
            cur++;
        } while (j < (int32_t)count_after_copy);
    }
}

/* Moves the grave card with the given serial number to the top of the pile: it is swapped with the
 * free slot past the last card, then the cards behind its old place shift down over the gap. */
GAME_FN(0x56c9e0, CDECLCALL, void, Grave_BringSerialToTop, (uint32_t player, uint32_t serial)) {
    uint32_t side = player & 1;
    uint32_t base = side * 0x351;                       /* the grave of one player, in cards */
    uint8_t *countp = (uint8_t *)(ADDR(Player_GraveCount) + base * 4);

    uint32_t count = *countp;
    int32_t i = (int32_t)count - 1;
    if (i < 0)
        return;

    uint32_t key = serial & 0xffff;
    uint32_t *p = (uint32_t *)(ADDR(Player_Grave) + (base + (uint32_t)i) * 4);

    for (;;) {
        uint32_t word = *p;
        uint32_t found = ((word >> 0x0c) & 1) + (((word >> 0x18) & 0x7f) << 1);
        if (found == key)
            break;

        i--;
        p--;
        if (i < 0)
            return;
    }

    uint32_t *entry = (uint32_t *)(ADDR(Player_Grave) + (base + (uint32_t)i) * 4);
    uint32_t *last = (uint32_t *)(ADDR(Player_Grave) + (base + count) * 4);
    CALL(Card_Swap, entry, last);

    uint32_t newCount = *countp;
    int32_t j = i;
    if (j >= (int32_t)newCount)
        return;

    uint32_t *cur = entry;
    do {
        CALL(Card_Copy, cur, cur + 1);
        newCount = *countp;
        j++;
        cur++;
    } while (j < (int32_t)newCount);
}

/* looks through a player's graveyard from the newest card down for one with the given id and copies it out */
GAME_FN(0x56cac0, CDECLCALL, uint32_t, Grave_GetCard, (uint32_t player, uint32_t card, Card *out)) {
    uint32_t side = player & 1;
    uint8_t count = *(uint8_t *)(ADDR(Player_GraveCount) + side * 0xd44);
    int32_t i = (int32_t)count - 1;

    if (i >= 0) {
        Card *p = (Card *)(ADDR(Player_Grave) + 4 * ((uint32_t)i + side * 0x351));
        while (i >= 0) {
            if ((p->word & 0xfff) == (card & 0xffff)) {
                CALL(Card_Copy, out, p);
                return 1;
            }
            --i;
            --p;
        }
    }
    return 0;
}

/* counts from 1, 0 if it isn't there */
GAME_FN(0x56cb40, CDECLCALL, int32_t, Grave_FindCard, (uint32_t player, uint32_t *card)) {
    uint32_t offset = (player & 1u) * 0xd44u;
    volatile uint8_t *grave_count = (volatile uint8_t *)(ADDR(Player_GraveCount) + offset);
    volatile uint32_t *grave_entry = (volatile uint32_t *)(ADDR(Player_Grave) + offset);
    uint32_t i = 0;

    if (*grave_count == 0)
        return 0;

    for (;;) {
        uint32_t version = CALL(Duel_GetVersion);
        uint32_t entry = *grave_entry;
        uint32_t target = *(volatile uint32_t *)card;
        int32_t matched;

        if ((int32_t)version <= 1000)
            matched = ((entry ^ target) & 0xfffu) == 0;
        else
            matched = target == entry;

        if (matched)
            return (int32_t)(i + 1);

        ++i;
        ++grave_entry;

        if ((int32_t)i < (int32_t)*grave_count)
            continue;

        return 0;
    }
}

/* how many copies of a card lie in a player's graveyard */
GAME_FN(0x56cbd0, CDECLCALL, int32_t, Grave_CountKind, (uint32_t player, int32_t id)) {
    Player *self = PLAYER_OF(player);
    int32_t count = 0;
    for (int32_t i = 0; i < (int32_t)self->grave_count; i++) {
        if ((uint16_t)CALL(Card_Kind, self->grave[i].id) == (uint16_t)id)
            count++;
    }
    return count;
}

GAME_FN(0x56cc50, CDECLCALL, uint32_t, Banished_RemoveAt, (uint32_t player, int32_t index)) {
    Player *self = PLAYER_OF(player);
    Card *banished = self->banished;
    uint16_t *how = self->banished_how;
    /* the count shares its word with the flags byte above it, so it is changed as a whole */
    uint16_t *counts = (uint16_t *)&self->banished_count;

    uint16_t word = *counts;
    if (index >= (int32_t)(word & 0xff))
        return 0;
    *counts = (word & 0xff00) | ((word - 1) & 0xff);

    uint32_t count = (word - 1) & 0xff;
    int32_t i = index;
    while (i < (int32_t)count) {
        CALL(Card_Copy, &banished[i], &banished[i + 1]);
        how[i] = how[i + 1];
        i++;
        count = *counts & 0xff;
    }
    return 1;
}

/* Takes the first card in a player's banished pile that matches key out of it. */
GAME_FN(0x56cd20, CDECLCALL, uint32_t, Banished_RemoveCard, (uint32_t player, const Card *key)) {
    uint32_t side = player & 1;
    uint8_t *counts = (uint8_t *)&GAME_VAR(uint8_t, ADDR(Player_BanishedCount)) + side * 0xd44;
    uint32_t *entries = (uint32_t *)((uint8_t *)&Player_Banished + side * 0xd44);
    uint8_t count = *counts;
    uint32_t i = 0;

    if (count != 0) {
        do {
            int match;
            if ((int32_t)CALL(Duel_GetVersion) > 1000)
                match = (key->word == entries[i]);
            else
                match = (((entries[i] ^ key->word) & 0xfff) == 0);
            if (match)
                return CALL(Banished_RemoveAt, player, i);
            i++;
        } while ((int32_t)i < (int32_t)count);
    }
    return 0;
}

GAME_FN(0x56cdc0, CDECLCALL, int32_t, Grave_CountMonsters, (uint32_t param_1)) {
    uint32_t idx = param_1 & 1;
    uint32_t stride = idx * 3396u; /* 0xd44 */
    uint32_t count = *(volatile uint8_t *)(ADDR(Player_GraveCount) + stride);
    int32_t result = 0;

    if (count != 0) {
        uint32_t i = 0;
        uint32_t addr = ADDR(Player_Grave) + stride;

        for (;;) {
            uint32_t value = (uint32_t)(*(volatile uint16_t *)addr) & 0xfff;
            uint32_t r = CALL(Card_Type, value);
            if ((uint16_t)r < 0x15) {
                result++;
            }

            count = *(volatile uint8_t *)(ADDR(Player_GraveCount) + stride);
            i++;
            addr += 4;
            if ((int32_t)i >= (int32_t)count) {
                break;
            }
        }
    }

    return result;
}

/* Counts the monsters among a player's banished cards; ones marked 0x80 in banished_how count only when asked for. */
GAME_FN(0x56ce40, CDECLCALL, uint32_t, Banished_CountMonsters, (uint32_t player, uint32_t include_marked)) {
    Player *self = PLAYER_OF(player);
    uint32_t monsters = 0;
    for (uint32_t i = 0; i < self->banished_count; i++) {
        if ((uint8_t)self->banished_how[i] == 0x80) {
            if (include_marked)
                monsters++;
        } else {
            uint32_t type = CALL(Card_Type, self->banished[i].id);
            if ((uint16_t)type < TYPE_TRAP)
                monsters++;
        }
    }
    return monsters;
}

/* Adds a card to a player's hand; tokens are refused and fusion cards go to the fusion pile instead. */
GAME_FN(0x56cef0, CDECLCALL, void, Hand_AddCard, (uint32_t player, uint32_t *card)) {
    uint32_t side = player & 1;
    uint16_t *hand_count = (uint16_t *)(ADDR(Player_HandCount) + side * 0x351 * 4);
    uint32_t count = *(uint8_t *)hand_count;
    uint32_t *slot = (uint32_t *)(ADDR(Player_Hand) + (count + side * 0x351) * 4);
    uint32_t word = *card;
    uint16_t kind, frame;

    if ((word & 0xfff) == 0) return;
    kind = (uint16_t)CALL(Card_Kind, (uint32_t)((uint16_t)word & 0xfff));
    if (kind >= KIND_INSECT_MONSTER_TOKEN) {
        kind = (uint16_t)CALL(Card_Kind, (uint32_t)((uint16_t)*(uint16_t *)card & 0xfff));
        if (kind <= KIND_SLIME_TOKEN) return;
    }
    frame = (uint16_t)CALL(Card_Frame, (uint32_t)(*(uint16_t *)card & 0xfff));
    if (frame == 2) {
        CALL(Fusion_AddCard, (*card >> 12) & 1, card);
        return;
    }
    CALL(Card_Copy, slot, card);
    {
        uint32_t value = *hand_count;
        uint32_t changed = (value + 1) ^ value;
        changed &= 0xff;
        *hand_count = (uint16_t)(changed ^ value);
    }
}

/* leaves a gap, Hand_CloseGaps comes later */
GAME_FN(0x56cfc0, CDECLCALL, void, Hand_EmptySlot, (uint32_t player, int32_t slot)) {
    Player *self = PLAYER_OF(player);
    if (slot < (int32_t)self->hand_count)
        self->hand[slot].id = 0;
}

/* Takes the first card in a player's hand that matches key out, moving the ones behind it over. */
GAME_FN(0x56d010, CDECLCALL, uint32_t, Hand_RemoveCard, (uint32_t player, uint32_t *key)) {
    uint32_t side = player & 1;
    uint32_t stride = side * 0xd44;
    uint8_t *hand_count = (uint8_t *)&Player_HandCount + stride;
    uint32_t *cards = (uint32_t *)((uint8_t *)&Player_Hand + stride);

    if (hand_count[0] == 0) {
        return 0;
    }

    uint32_t i = 0;
    do {
        uint32_t match;
        if ((int32_t)CALL(Duel_GetVersion) <= 1000) {
            match = ((cards[i] ^ *key) & 0xfff) == 0;
        } else {
            match = cards[i] == *key;
        }
        if (match) {
            /* the deck count sits in the next byte and is written back untouched */
            uint16_t counts = FIELD(uint16_t, hand_count, 0);
            counts = (uint16_t)((counts & 0xff00) | ((counts - 1) & 0xff));
            FIELD(uint16_t, hand_count, 0) = counts;

            for (uint32_t j = i; j < hand_count[0]; j++)
                CALL(Card_Copy, &cards[j], &cards[j + 1]);
            return 1;
        }
        i++;
    } while (i < hand_count[0]);
    return 0;
}

/* The place in a player's hand of the first card that matches key, or -1. */
GAME_FN(0x56d100, CDECLCALL, int32_t, Hand_FindCard, (uint32_t player, Card *key)) {
    Player *self = PLAYER_OF(player);
    if (self->hand_count == 0)
        return -1;
    for (uint32_t i = 0; ; i++) {
        uint32_t match;
        if ((int32_t)CALL(Duel_GetVersion) <= 1000)
            match = ((self->hand[i].word ^ key->word) & 0xfff) == 0;
        else
            match = self->hand[i].word == key->word;
        if (match)
            return (int32_t)i;
        if ((int32_t)(i + 1) >= (int32_t)self->hand_count)
            return -1;
    }
}

/* Closes empty slots in a hand by shifting the cards behind them down. The count is
 * reached as a word: the deck count shares it, so it must not be touched */
GAME_FN(0x56d190, CDECLCALL, void, Hand_CloseGaps, (uint32_t player)) {
    uint16_t *hand_count = (uint16_t *)(ADDR(Player_HandCount) + (player & 1) * 0xd44);
    uint32_t *card = (uint32_t *)(ADDR(Player_Hand) + (player & 1) * 0xd44);
    int32_t slot = 0;
    uint32_t word = *hand_count;
    if ((word & 0xff) == 0) return;
    do {
        if ((*card & 0xfff) == 0) {
            word ^= ((word - 1) ^ word) & 0xff;
            *hand_count = (uint16_t)word;
            int32_t move = slot;
            uint32_t *dst = card;
            if (slot < (int32_t)(word & 0xff)) {
                do {
                    CALL(Card_Copy, dst, dst + 1);
                    move++;
                    dst++;
                } while (move < (int32_t)(*(volatile uint8_t *)hand_count));
            }
        } else {
            slot++;
            card++;
        }
        word = *hand_count;
    } while (slot < (int32_t)(word & 0xff));
}

GAME_FN(0x56d240, CDECLCALL, int32_t, Hand_FindSpell, (uint32_t player)) {
    Player *self = PLAYER_OF(player);
    if (self->hand_count == 0)
        return -1;
    for (int32_t i = 0; ; i++) {
        uint32_t kind = self->hand[i].id;
        if (kind != 0 && (uint16_t)CALL(Card_Type, kind) == TYPE_SPELL)
            return i;
        if (i + 1 >= (int32_t)self->hand_count)
            break;
    }
    return -1;
}

GAME_FN(0x56d2c0, CDECLCALL, int32_t, Hand_CountKind, (uint32_t player, int32_t kind)) {
    Player *self = PLAYER_OF(player);
    if (self->hand_count == 0)
        return 0;
    int32_t count = 0;
    for (uint32_t i = 0; ; i++) {
        if ((uint16_t)CALL(Card_Kind, self->hand[i].id) == (uint16_t)kind)
            count++;
        if (i + 1 >= self->hand_count)
            break;
    }
    return count;
}

/* finds the hand card whose card kind is the given one, -1 if there is none */
GAME_FN(0x56d340, CDECLCALL, int32_t, Hand_FindKind, (uint32_t player, uint32_t kind))
{
    Player *self = PLAYER_OF(player);
    for (uint32_t i = 0; i < self->hand_count; i++) {
        if ((uint16_t)CALL(Card_Kind, self->hand[i].id) == (uint16_t)kind)
            return i;
    }
    return -1;
}

/* the hand is open to the other player (Player_State bit 3) */
GAME_FN(0x56d3c0, CDECLCALL, uint32_t, Player_HandIsOpen, (uint32_t player))
{
    return PLACE_OF(player, PLACE_ITSELF)->state >> PLAYER_FLAG_HAND_OPEN & 1;
}

/* Eye of Truth, Ceremonial Bell and Respect Play */
GAME_FN(0x56d3f0, CDECLCALL, uint32_t, Player_HandIsShown, (uint32_t player))
{
    int32_t count;
    count = (int32_t)CALL(Field_CountActive, 1 - player, KIND_THE_EYE_OF_TRUTH);
    if (count > 0) {
        return 1;
    }
    count = (int32_t)CALL(Field_CountActiveBoth, KIND_CEREMONIAL_BELL);
    if (count > 0) {
        return 1;
    }
    if (player == (Duel_Phase & 1)) {
        count = (int32_t)CALL(Field_CountActiveBoth, KIND_RESPECT_PLAY);
        if (count > 0) {
            return 1;
        }
    }
    return 0;
}

/* shuffles the hand with a Fisher-Yates pass, unless the other player may see it (0xd44 is one
 * player's whole table, so the two hands sit 0xd44 apart and 0x6cc bytes behind the hand count) */
GAME_FN(0x56d460, CDECLCALL, uint32_t, Hand_Shuffle, (uint32_t player))
{
    if (CALL(Player_HandIsOpen, player) != 0)
        return 0;

    uint32_t side = player & 1u;
    uint8_t count = (&Player_HandCount)[side * 0xd44u];
    if (count < 2)
        return 0;

    uint32_t last = (uint32_t)count - 1u;
    if ((int32_t)last <= 0)
        return 1;

    uint32_t hand_offset = side * 0x351u;   /* the same 0xd44 bytes, in cards */
    uint32_t *hands = &Player_Hand;
    uint32_t *last_card = &hands[hand_offset + last];
    int32_t range = (int32_t)count;
    uint32_t left = last;
    uint32_t swap;

    do {
        int32_t r = (int32_t)CALL(Rand_Range, range);
        uint32_t *picked = &hands[hand_offset + (uint32_t)r];
        CALL(Card_Copy, &swap, picked);
        CALL(Card_Copy, picked, last_card);
        CALL(Card_Copy, last_card, &swap);
        last_card -= 1;
        range -= 1;
        left -= 1;
    } while (left != 0);

    return 1;
}
