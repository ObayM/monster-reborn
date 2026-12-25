/* The save: trunk, decks, limits and win records */
#include "../types/duel.h"

/* Builds the starter deck from the built-in table of card kinds: main deck section first, then fusion deck. */
GAME_FN(0x5bdc50, CDECLCALL, void, Deck_MakeStarter, (void)) {
    Deck_MainCount = 0;
    Deck_SideCount = 0;
    Deck_FusionCount = 0;

    /* table cursor in 4-byte steps; the original also lets its high 16 bits ride along into Card_FromKind */
    uint32_t cursor = 1;
    int32_t count = GAME_VAR(int32_t, ADDR(Deck_StarterRecipe));
    if (count > 0) {
        cursor = count + 1;
        uint32_t entry = 0x5dd9b8;
        for (int32_t i = 0; i < count; i++) {
            uint32_t kind = (cursor & 0xffff0000u) | *(uint16_t *)entry;
            entry += 4;
            uint16_t id = (uint16_t)CALL(Card_FromKind, kind);
            *(uint16_t *)(ADDR(Deck_Main) + Deck_MainCount * 2u) = id;
            Deck_MainCount = (uint16_t)(Deck_MainCount + 1);
            uint32_t owned = CALL(Deck_CountCard, 0, id);
            cursor = CALL(Trunk_AddUpTo, id, owned);
            *(uint16_t *)(ADDR(Trunk_Cards) + id * 2u) |= 0x4000;
        }
        cursor = count + 1;
    }

    count = GAME_VAR(int32_t, ADDR(Deck_StarterRecipe) + cursor * 4);
    cursor++;
    if (count > 0) {
        uint32_t entry = ADDR(Deck_StarterRecipe) + cursor * 4;
        for (int32_t i = 0; i < count; i++) {
            uint32_t kind = (cursor & 0xffff0000u) | *(uint16_t *)entry;
            entry += 4;
            uint16_t id = (uint16_t)CALL(Card_FromKind, kind);
            *(uint16_t *)(ADDR(Deck_Fusion) + Deck_FusionCount * 2u) = id;
            Deck_FusionCount = (uint16_t)(Deck_FusionCount + 1);
            uint32_t owned = CALL(Deck_CountCard, 0, id);
            cursor = CALL(Trunk_AddUpTo, id, owned);
            *(uint16_t *)(ADDR(Trunk_Cards) + id * 2u) |= 0x4000;
        }
    }
}

/* How many copies of one card a deck set holds, counting its main and fusion decks. */
GAME_FN(0x5bdd50, CDECLCALL, int32_t, Deck_CountCard, (uint32_t index, uint32_t value)) {
    uint32_t set = index * 0xe2u;       /* one deck set takes 0xe2 bytes */
    uint16_t card = (uint16_t)value;
    int32_t count = 0;

    uint32_t in_deck = *(uint16_t *)(ADDR(Deck_MainCount) + set);
    uint16_t *slot = (uint16_t *)(ADDR(Deck_Main) + set);
    for (uint32_t i = 0; i < in_deck; i++) {
        if (*slot++ == card) count++;
    }

    in_deck = *(uint16_t *)(ADDR(Deck_FusionCount) + set);
    slot = (uint16_t *)(ADDR(Deck_Fusion) + set);
    for (uint32_t i = 0; i < in_deck; i++) {
        if (*slot++ == card) count++;
    }

    return count;
}

/* copies the default player name into the save */
GAME_FN(0x5be0a0, CDECLCALL, uint32_t, Save_SetDefaultName, (void))
{
    return CALL(Crt_StrNCopy, ADDR(Save_Name), ADDR(Save_DefaultName), 8);
}

GAME_FN(0x5be0c0, CDECLCALL, uint32_t, Save_IsValid, (void))
{
    if (Save_Magic != 0xfba5) return 0;
    uint16_t *word = (uint16_t *)ADDR(Save_Data);
    uint16_t sum = 0;
    for (uint32_t i = 0; i < 0x8c2; i++) sum += word[i];
    return Save_Checksum == (uint16_t)-sum;
}

GAME_FN(0x5be100, CDECLCALL, uint32_t, Save_UpdateChecksum, (void)) {
    uint16_t *word = (uint16_t *)ADDR(Save_Data);
    uint16_t sum = 0;
    Save_Magic = 0xfba5;
    for (uint32_t i = 0; i < 0x8c2; i++) sum += word[i];
    Save_Checksum = (uint16_t)-sum;
    return (uint32_t)(uintptr_t)(word + 0x8c2);
}

GAME_FN(0x5be160, CDECLCALL, uint32_t, Save_Reset, (void))
{
    CALL(MemZero, &Save_Data, 0x1188);
    Save_DisplayMode = 0x10;
    Save_Volume = 0xff;
    guest_shift(4);   /* a jmp */
    return CALL(Save_SetDefaultName);
}

/* how many copies a deck may have */
GAME_FN(0x5be190, CDECLCALL, uint32_t, Card_GetLimit, (uint32_t idx)) {
    uint32_t id = CALL(Card_Kind, idx) & 0xffff;
    uint32_t entry = 0;
    uint32_t limits = ADDR(Card_Limits);        /* pairs of words: kind, then how many are allowed */
    for (;;) {
        if (id == FIELD(uint16_t, (void *)limits, 0)) {
            break;
        }
        limits += 4;
        entry++;
        if (!((int32_t)limits < STR(0x5efc64, "<FONT color=\"#808080\">"))) {
            return 3;
        }
    }
    if (Save_UseForbiddenList == 0 && FIELD(uint16_t, (void *)0x5efbce, entry * 4) == 0) {
        return 1;
    }
    return FIELD(uint16_t, (void *)0x5efbce, entry * 4);
}

/* the trunk word of a card kind, through the id of one of its pictures */
static uint16_t Trunk_EntryOfKind(uint32_t kind) {
    uint32_t id = CALL(Card_FromKind, kind);
    return *(uint16_t *)(ADDR(Trunk_Cards) + (id & 0xffff) * 2);
}

/* counts the other pictures of the card too */
GAME_FN(0x5be1f0, CDECLCALL, uint32_t, Deck_HasRoomForCopy, (uint32_t card)) {
    uint16_t entry = *(uint16_t *)(ADDR(Trunk_Cards) + (card & 0xffff) * 2);
    int32_t copies = ((entry >> 12) & 3) + ((entry >> 10) & 3) + ((entry >> 8) & 3);
    int32_t limit = (int32_t)CALL(Card_GetLimit, card);
    uint32_t kind = CALL(Card_Kind, card) & 0xffff;
    uint32_t partner = 0, second = 0;
    /* 0 none, 1 the partner's deck counts too, 2 only its third count, 3 two partners */
    int share = 0;

    switch (kind) {
    case KIND_SUPER_POLYMERIZATION: partner = KIND_POLYMERIZATION; share = 1; break;
    case KIND_POLYMERIZATION: partner = KIND_SUPER_POLYMERIZATION; share = 1; break;
    case KIND_HARPIE_LADY: partner = KIND_CYBER_HARPIE_LADY; share = 1; break;
    case KIND_CYBER_HARPIE_LADY: partner = KIND_HARPIE_LADY; share = 1; break;
    case KIND_BLUE_EYES_WHITE_DRAGON: partner = KIND_BLUE_EYES_BABY_DRAGON; share = 1; break;
    case KIND_BLUE_EYES_BABY_DRAGON: partner = KIND_BLUE_EYES_WHITE_DRAGON; share = 1; break;
    case KIND_FLAME_SWORDSMAN: partner = KIND_FLAME_SWORDSMAN_2; share = 2; break;
    case KIND_FLAME_SWORDSMAN_2: partner = KIND_FLAME_SWORDSMAN; share = 2; break;
    case KIND_GAIA_THE_FIERCE_KNIGHT: partner = KIND_GAIA_THE_FIERCE_KNIGHT_2; share = 1; break;
    case KIND_GAIA_THE_FIERCE_KNIGHT_2: partner = KIND_GAIA_THE_FIERCE_KNIGHT; share = 1; break;
    case KIND_CELTIC_GUARDIAN: partner = KIND_CELTIC_GUARDIAN_2; share = 1; break;
    case KIND_CELTIC_GUARDIAN_2: partner = KIND_CELTIC_GUARDIAN; share = 1; break;
    case KIND_KURIBOH: partner = KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE; share = 1; break;
    case KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE: partner = KIND_KURIBOH; share = 1; break;
    case KIND_TIGER_AXE: partner = KIND_TIGER_AXE_2; share = 1; break;
    case KIND_TIGER_AXE_2: partner = KIND_TIGER_AXE; share = 1; break;
    case KIND_THOUSAND_DRAGON: partner = KIND_THOUSAND_DRAGON_2; share = 2; break;
    case KIND_THOUSAND_DRAGON_2: partner = KIND_THOUSAND_DRAGON; share = 2; break;
    case KIND_PENDULUM_MACHINE: partner = KIND_PENDULUM_MACHINE_2; share = 1; break;
    case KIND_PENDULUM_MACHINE_2: partner = KIND_PENDULUM_MACHINE; share = 1; break;
    case KIND_LAUNCHER_SPIDER: partner = KIND_LAUNCHER_SPIDER_2; share = 1; break;
    case KIND_LAUNCHER_SPIDER_2: partner = KIND_LAUNCHER_SPIDER; share = 1; break;
    case KIND_DARK_MAGICIAN: partner = KIND_SKILLED_DARK_MAGICIAN; second = KIND_DARK_ERADICATOR_WARLOCK; share = 3; break;
    case KIND_SKILLED_DARK_MAGICIAN: partner = KIND_DARK_MAGICIAN; second = KIND_DARK_ERADICATOR_WARLOCK; share = 3; break;
    case KIND_DARK_ERADICATOR_WARLOCK: partner = KIND_DARK_MAGICIAN; second = KIND_SKILLED_DARK_MAGICIAN; share = 3; break;
    default: break;
    }

    if (share == 1) {
        copies += (Trunk_EntryOfKind(partner) >> 8) & 3;
        copies += (Trunk_EntryOfKind(partner) >> 10) & 3;
    } else if (share == 2) {
        copies += (Trunk_EntryOfKind(partner) >> 12) & 3;
    } else if (share == 3) {
        copies += (Trunk_EntryOfKind(partner) >> 8) & 3;
        copies += (Trunk_EntryOfKind(partner) >> 10) & 3;
        copies += (Trunk_EntryOfKind(second) >> 8) & 3;
        copies += (Trunk_EntryOfKind(second) >> 10) & 3;
    }
    return copies < limit;
}

/* Does nothing. */
GAME_FN(0x5BE820, CDECLCALL, void, Trunk_BeforeAdd, (void)) {
    return;
}

GAME_FN(0x5be830, CDECLCALL, uint32_t, Trunk_AddCard, (uint32_t card)) {
    CALL(Trunk_BeforeAdd, card);

    uint16_t *slot = (uint16_t *)ADDR(Trunk_Cards) + (card & 0xffff);
    uint16_t entry = *slot;

    if ((entry & 0xff) != 0xff) {
        *slot = (entry & 0xff00) | ((entry + 1) & 0xff);
        Trunk_AddedCount++;
    }
    return entry;
}

GAME_FN(0x5be880, CDECLCALL, void, Trunk_AddUpTo, (uint32_t card, uint32_t count)) {
    uint16_t wanted = (uint16_t)count;

    CALL(Trunk_BeforeAdd, card);

    uint16_t *slot = (uint16_t *)ADDR(Trunk_Cards) + (card & 0xffff);
    while ((*slot & 0xff) < wanted) {
        *slot = (*slot & 0xff00) | ((*slot + 1) & 0xff);
        Trunk_AddedCount++;
    }
}

/* Adds a card to the main deck and counts one more copy of it in the trunk.
 * The count sits in bits 8-9 of the trunk entry, so adding 0x100 to it may
 * carry into the bits above; the expression wraps there instead. */
GAME_FN(0x5be8e0, CDECLCALL, void, Deck_AddCard, (uint32_t card)) {
    CALL(Trunk_BeforeAdd, card);
    if (CALL(Deck_HasRoomForCopy, card) != 0 && Deck_MainCount < 80) {
        uint16_t *trunk = &Trunk_Cards;
        uint16_t *deck = &Deck_Main;
        uint32_t id = card & 0xffff;
        uint32_t word = trunk[id];
        uint32_t counted = ((((word & 0xff00) + 0x100) ^ word) & 0x300) ^ word;
        uint32_t count = Deck_MainCount;

        trunk[id] = (uint16_t)counted;
        deck[count] = (uint16_t)card;
        Deck_MainCount = (uint16_t)(Deck_MainCount + 1);
    }
}

GAME_FN(0x5be950, CDECLCALL, void, SideDeck_AddCard, (uint32_t card)) {
    CALL(Trunk_BeforeAdd, card);
    if (!CALL(Deck_HasRoomForCopy, card) || Deck_SideCount >= 0xf)
        return;

    uint16_t *slot = (uint16_t *)ADDR(Trunk_Cards) + (card & 0xffff);
    uint16_t count = Deck_SideCount;
    *slot = (*slot & 0xf3ff) | ((*slot + 0x400) & 0xc00);   /* one more in the side deck count */
    ((uint16_t *)&Deck_Side)[count] = (uint16_t)card;
    Deck_SideCount = count + 1;
}

/* Puts a card into the fusion deck while there is room and its copy limit allows it. */
GAME_FN(0x5be9c0, CDECLCALL, void, FusionDeck_AddCard, (uint32_t card)) {
    uint32_t index = card & 0xffff;

    CALL(Trunk_BeforeAdd, card);

    uint16_t entry = (&Trunk_Cards)[index];
    uint32_t limit = CALL(Card_GetLimit, card);

    if ((int32_t)(entry >> 12 & 3) < (int32_t)limit && Deck_FusionCount < 15) {
        uint16_t count = Deck_FusionCount;
        (&Deck_Fusion)[count] = (uint16_t)card;
        Deck_FusionCount = (uint16_t)(count + 1);

        uint32_t copies = ((entry & 0xf000u) + 0x1000u) ^ entry;
        (&Trunk_Cards)[index] = (uint16_t)((copies & 0x3000u) ^ entry);
    }
}

/* A bit per card pack: only the ones up to this edition. */
GAME_FN(0x5bea40, CDECLCALL, uint32_t, CardPack_GetMask, (void)) {
    uint32_t edition = CALL(Edition_Get);
    return (edition & 0xffff0000) | ((1u << (edition & 0x1f)) & 0xffff);
}

/* The bits of every pack up to and including this edition. */
GAME_FN(0x5bea60, CDECLCALL, uint32_t, CardPack_GetMaskUpTo, (void)) {
    uint32_t edition = CALL(Edition_Get);
    return (1u << ((edition + 1) & 0x1f)) - 1;
}

/* Takes out of one pile of the deck every card that may not stay there: a pile may not hold more
 * copies of a card than the trunk says the player owns, nor a card the current card pack lacks.
 * The pile's copy count of a kept card is counted up. Returns 1 if anything was taken out. */
static uint32_t Deck_FilterPile(uint16_t *pile, uint16_t *count, uint32_t add_mask, uint32_t field_shift, uint32_t field_mask)
{
    uint32_t removed = 0;
    int32_t i = 0;
    uint16_t *slot = pile;
    uint16_t *trunk = &Trunk_Cards;
    if (*count != 0) {
        do {
            uint32_t index = *slot;
            uint32_t entry = CALL(CardPack_GetEntry, index);
            uint32_t pack_mask = CALL(CardPack_GetMaskUpTo);
            uint32_t kept = 0;
            if ((uint16_t)(entry & pack_mask) != 0) {
                if (CALL(Deck_HasRoomForCopy, index) != 0) {
                    uint32_t trunk_entry = trunk[index];
                    if (((trunk_entry >> field_shift) & 3) < (trunk_entry & 0xff)) {
                        uint32_t raised = (((trunk_entry & add_mask) + (1u << field_shift)) ^ trunk_entry);
                        kept = 1;
                        trunk[index] = (uint16_t)((raised & field_mask) ^ trunk_entry);
                    }
                }
            }
            if (!kept) {
                *count = (uint16_t)(*count - 1);
                removed = 1;
                i--;
                *slot = pile[*count];
                slot--;
            }
            i++;
            slot++;
        } while (i < (int32_t)*count);
    }
    return removed;
}

/* Counts the copies of every card anew, then trims the main, fusion and side deck down to what may stay. */
GAME_FN(0x5bea80, CDECLCALL, uint32_t, Deck_RemoveForbidden, (void)) {
    uint32_t removed = 0;
    uint16_t *trunk = &Trunk_Cards;
    do {
        *trunk &= 0xc0ff;
        trunk++;
    } while ((uint32_t)trunk < 0xa54ccc);

    removed |= Deck_FilterPile(&Deck_Main, &Deck_MainCount, 0xff00, 8, 0x300);
    removed |= Deck_FilterPile(&Deck_Fusion, &Deck_FusionCount, 0xf000, 12, 0x3000);
    removed |= Deck_FilterPile(&Deck_Side, &Deck_SideCount, 0xfc00, 10, 0xc00);
    return removed;
}

/* Wipes the deck and the copy counts kept for every card. */
GAME_FN(0x5bed00, CDECLCALL, uint32_t, Deck_Clear, (void)) {
    for (uint32_t i = 0; i < 1115; i++)
        (&Trunk_Cards)[i] &= 0xc0ff;

    Deck_SideCount = 0;
    Deck_MainCount = 0;
    Deck_FusionCount = 0;
    return 0;
}

/* One more win for a player, at most 0x7ff. */
GAME_FN(0x5bed30, CDECLCALL, void, Record_AddWin, (int32_t player)) {
    uint32_t *entry = &((uint32_t *)ADDR(Record_Results))[player];
    uint32_t value = *entry;
    if ((value & 0x7ff) < 0x7ff)
        *entry = (((value + 1) ^ value) & 0x7ff) ^ value;
}

/* One more loss for a player, at most 0x7ff. */
GAME_FN(0x5bed60, CDECLCALL, void, Record_AddLoss, (uint32_t index)) {
    uint32_t *entry = (uint32_t *)((uintptr_t)&Record_Results + index * 4);
    uint32_t value = *entry;
    if ((value & 0x3ff800) < 0x3ff800)
        *entry = ((((value & 0xfffff800) + 0x800) ^ value) & 0x3ff800) ^ value;
}

/* One more draw for a player, at most 0x3ff. Returns the wins and losses so far. */
GAME_FN(0x5beda0, CDECLCALL, uint32_t, Record_AddDraw, (uint32_t index)) {
    uint32_t *entry = &GAME_VAR(uint32_t, ADDR(Record_Results) + 4 * index);   /* Record_Results[index] */
    uint32_t value = *entry;
    uint32_t draws = value & 0xffc00000;
    if (draws == 0xffc00000)
        return value;
    uint32_t old = value & 0x3fffff;
    *entry = (draws + 0x400000) ^ old;
    return old;
}

/* 1 if the trunk holds a card that a pack up to the current one offers, but the current one does not */
GAME_FN(0x5bedd0, CDECLCALL, uint32_t, Trunk_HasOlderCards, (void)) {
    uint32_t card = 1;
    uint32_t slot = ADDR(Trunk_CardFlags);
    do {
        if (GAME_VAR(uint8_t, slot) != 0) {
            uint32_t entry = CALL(CardPack_GetEntry, card);
            uint32_t up_to = CALL(CardPack_GetMaskUpTo);
            if ((entry & up_to & 0xffff) != 0) {
                entry = CALL(CardPack_GetEntry, card);
                uint32_t current = CALL(CardPack_GetMask);
                if ((entry & current & 0xffff) == 0)
                    return 1;
            }
        }
        slot += 2;
        card++;
    } while ((int32_t)slot < ADDR(Trunk_CardFlagsEnd));
    return 0;
}

/* The computer's level at the very beginning, once per save. */
GAME_FN(0x5bee30, CDECLCALL, void, Level_Init, (void)) {
    if (Level_IsSet == 0) {
        uint8_t level = (uint8_t)(1 - (uint8_t)(Level_Stage << 1));
        Level_Current = level;
        Level_Previous = level;
        Level_Stage = (uint8_t)CALL(Trunk_HasOlderCards);
        Save_UseForbiddenList = 0;
        Level_IsSet = 1;
    }
}
