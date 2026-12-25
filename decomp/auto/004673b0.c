#include "../types/deck_table.h"
#include "../types/duel.h"

/* how many copies of a card kind sit in one of the deck rows */
static uint32_t Count_Kind_In_Row(void *self, uint32_t row, uint32_t kind) {
    uint32_t id = CALL(Card_FromKind, kind) & 0xffffu;
    return CALL(DeckTable_CountCopies, self, row, id);
}

/* how many copies of a card kind sit in main and side deck together */
static uint32_t Count_Kind_In_Main_And_Side(void *self, uint32_t kind) {
    uint32_t count = Count_Kind_In_Row(self, DECK_ROW_MAIN, kind);
    count += Count_Kind_In_Row(self, DECK_ROW_SIDE, kind);
    return count;
}

/* 1 if this card and its fusion counterpart together stay under the copy limit */
GAME_FN(0x4673b0, THISCALL, uint32_t, DeckTable_IsUnderCopyLimit, (void *self, uint32_t card)) {
    uint32_t copies = CALL(DeckTable_CountCopies, self, DECK_ROW_FUSION, card);
    copies += CALL(DeckTable_CountCopies, self, DECK_ROW_SIDE, card);
    copies += CALL(DeckTable_CountCopies, self, DECK_ROW_MAIN, card);

    uint32_t limit = CALL(Card_GetLimit, card);
    uint16_t kind = CALL(Card_Kind, card) & 0xffffu;

    switch (kind) {
    case KIND_BLUE_EYES_WHITE_DRAGON:
        copies += Count_Kind_In_Main_And_Side(self, KIND_BLUE_EYES_BABY_DRAGON);
        break;
    case KIND_BLUE_EYES_BABY_DRAGON:
        copies += Count_Kind_In_Main_And_Side(self, KIND_BLUE_EYES_WHITE_DRAGON);
        break;

    case KIND_FLAME_SWORDSMAN:
        copies += Count_Kind_In_Row(self, DECK_ROW_FUSION, KIND_FLAME_SWORDSMAN_2);
        break;
    case KIND_FLAME_SWORDSMAN_2:
        copies += Count_Kind_In_Row(self, DECK_ROW_FUSION, KIND_FLAME_SWORDSMAN);
        break;

    case KIND_DARK_MAGICIAN:
        copies += Count_Kind_In_Main_And_Side(self, KIND_SKILLED_DARK_MAGICIAN);
        copies += Count_Kind_In_Main_And_Side(self, KIND_DARK_ERADICATOR_WARLOCK);
        break;
    case KIND_SKILLED_DARK_MAGICIAN:
        copies += Count_Kind_In_Main_And_Side(self, KIND_DARK_MAGICIAN);
        copies += Count_Kind_In_Main_And_Side(self, KIND_DARK_ERADICATOR_WARLOCK);
        break;
    case KIND_DARK_ERADICATOR_WARLOCK:
        copies += Count_Kind_In_Main_And_Side(self, KIND_DARK_MAGICIAN);
        copies += Count_Kind_In_Main_And_Side(self, KIND_SKILLED_DARK_MAGICIAN);
        break;

    case KIND_GAIA_THE_FIERCE_KNIGHT:
        copies += Count_Kind_In_Main_And_Side(self, KIND_GAIA_THE_FIERCE_KNIGHT_2);
        break;
    case KIND_GAIA_THE_FIERCE_KNIGHT_2:
        copies += Count_Kind_In_Main_And_Side(self, KIND_GAIA_THE_FIERCE_KNIGHT);
        break;

    case KIND_CELTIC_GUARDIAN:
        copies += Count_Kind_In_Main_And_Side(self, KIND_CELTIC_GUARDIAN_2);
        break;
    case KIND_CELTIC_GUARDIAN_2:
        copies += Count_Kind_In_Main_And_Side(self, KIND_CELTIC_GUARDIAN);
        break;

    case KIND_KURIBOH:
        copies += Count_Kind_In_Main_And_Side(self, KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE);
        break;
    case KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE:
        copies += Count_Kind_In_Main_And_Side(self, KIND_KURIBOH);
        break;

    case KIND_HARPIE_LADY:
        copies += Count_Kind_In_Main_And_Side(self, KIND_CYBER_HARPIE_LADY);
        break;
    case KIND_CYBER_HARPIE_LADY:
        copies += Count_Kind_In_Main_And_Side(self, KIND_HARPIE_LADY);
        break;

    case KIND_TIGER_AXE:
        copies += Count_Kind_In_Main_And_Side(self, KIND_TIGER_AXE_2);
        break;
    case KIND_TIGER_AXE_2:
        copies += Count_Kind_In_Main_And_Side(self, KIND_TIGER_AXE);
        break;

    case KIND_THOUSAND_DRAGON:
        copies += Count_Kind_In_Row(self, DECK_ROW_FUSION, KIND_THOUSAND_DRAGON_2);
        break;
    case KIND_THOUSAND_DRAGON_2:
        copies += Count_Kind_In_Row(self, DECK_ROW_FUSION, KIND_THOUSAND_DRAGON);
        break;

    case KIND_PENDULUM_MACHINE:
        copies += Count_Kind_In_Main_And_Side(self, KIND_PENDULUM_MACHINE_2);
        break;
    case KIND_PENDULUM_MACHINE_2:
        copies += Count_Kind_In_Main_And_Side(self, KIND_PENDULUM_MACHINE);
        break;

    case KIND_LAUNCHER_SPIDER:
        copies += Count_Kind_In_Main_And_Side(self, KIND_LAUNCHER_SPIDER_2);
        break;
    case KIND_LAUNCHER_SPIDER_2:
        copies += Count_Kind_In_Main_And_Side(self, KIND_LAUNCHER_SPIDER);
        break;

    case KIND_POLYMERIZATION:
        copies += Count_Kind_In_Main_And_Side(self, KIND_SUPER_POLYMERIZATION);
        break;
    case KIND_SUPER_POLYMERIZATION:
        copies += Count_Kind_In_Main_And_Side(self, KIND_POLYMERIZATION);
        break;

    default:
        break;
    }

    return (int32_t)copies < (int32_t)limit;
}
