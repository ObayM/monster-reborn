#include "../types/duel_list.h"

/* which card frames each list to declare from collects */
static int Frame_InDeclareList(uint32_t frame, int32_t list_kind) {
    switch (frame) {
        case 0: return list_kind == 0x2a;
        case 1: return list_kind == 0x2b;
        case 2: return list_kind == 0x2c;
        case 3: return list_kind == 0x2c;
        case 7: return list_kind == 0x2d;
        case 8: return list_kind == 0x2e;
        default: return 0;
    }
}

/* For declaring a card: every card in the packs with the wanted frame. */
GAME_FN(0x43a930, THISCALL, void, DuelList_CollectByKind, (DuelList *self)) {
    int32_t kind = self->kind;
    if (kind < LIST_DECLARE_FIRST || kind > LIST_DECLARE_LAST) return;

    uint32_t mask = CALL(CardPack_GetMaskUpTo);
    uint32_t count = 0;
    for (int32_t card = 1; card < 0x45b; card++) {
        uint32_t entry = CALL(CardPack_GetEntry, card);
        if (((entry & mask) & 0xffff) == 0) continue;
        uint32_t frame = CALL(Card_Frame, card) & 0xffff;
        if (Frame_InDeclareList(frame, kind)) count++;
    }

    uint8_t *begin = self->cards.first;
    uint8_t *end = self->cards.last;
    uint32_t size;
    if (begin == 0) size = 0;
    else size = (uint32_t)(((int32_t)(end - begin)) >> 2);

    if (size < count) {
        uint32_t missing = count - size;
        uint32_t fill[2];
        fill[0] = 0;
        fill[1] = mask;
        end = self->cards.last;
        CALL(Vector_InsertN32, &self->cards, end, missing, fill);
    } else {
        if (begin != 0) {
            uint32_t extra = (uint32_t)(((int32_t)(end - begin)) >> 2);
            if (count < extra) {
                uint8_t *keep = begin + count * 4;
                uint8_t *tail = self->cards.last;
                CALL(Vector_EraseTail32, &self->cards, keep, tail);
            }
        }
    }

    uint32_t inserted = 0;
    uint32_t offset = 0;
    for (int32_t card = 1; card < 0x45b; card++) {
        uint32_t entry = CALL(CardPack_GetEntry, card);
        if (((entry & mask) & 0xffff) == 0) continue;
        uint32_t frame = CALL(Card_Frame, card) & 0xffff;
        if (Frame_InDeclareList(frame, kind)) {
            uint8_t *first = self->cards.first;
            *(uint32_t *)(first + offset) = (uint32_t)card;
            inserted++;
            offset += 4;
        }
    }

    uint8_t *base = self->cards.first;
    CALL(Qsort_Sort, base, inserted, 4, AT_Card_CompareOrder);
}
