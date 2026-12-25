#include "../decomp.h"

/* Sums card counts for a card and its linked cards, comparing against a lookup value. */
static uint32_t CardCheck_Slot_4673b0(void *self, uint32_t mode, uint32_t card) {
    uint32_t id = CALL(Card_FromKind, card) & 0xffffu;
    return CALL(DeckTable_CountCopies, self, mode, id);
}

static uint32_t CardCheck_Pair_4673b0(void *self, uint32_t card) {
    uint32_t acc = CardCheck_Slot_4673b0(self, 0, card);
    acc += CardCheck_Slot_4673b0(self, 1, card);
    return acc;
}

GAME_FN(0x4673b0, THISCALL, uint32_t, DeckTable_IsUnderCopyLimit, (void *self, uint32_t arg1)) {
    uint32_t sum;
    uint32_t limit;
    uint32_t id;

    sum = CALL(DeckTable_CountCopies, self, 2, arg1);
    sum += CALL(DeckTable_CountCopies, self, 1, arg1);
    sum += CALL(DeckTable_CountCopies, self, 0, arg1);

    limit = CALL(Card_GetLimit, arg1);
    id = CALL(Card_Kind, arg1) & 0xffffu;

    switch (id) {
    case 0x0u:
        sum += CardCheck_Pair_4673b0(self, 0x7d0u);
        break;
    case 0x7d0u:
        sum += CardCheck_Pair_4673b0(self, 0x0u);
        break;

    case 0xeu:
        sum += CardCheck_Slot_4673b0(self, 2, 0x7deu);
        break;
    case 0x7deu:
        sum += CardCheck_Slot_4673b0(self, 2, 0xeu);
        break;

    case 0x22u:
        sum += CardCheck_Pair_4673b0(self, 0x4bau);
        sum += CardCheck_Pair_4673b0(self, 0x7f2u);
        break;
    case 0x4bau:
        sum += CardCheck_Pair_4673b0(self, 0x22u);
        sum += CardCheck_Pair_4673b0(self, 0x7f2u);
        break;
    case 0x7f2u:
        sum += CardCheck_Pair_4673b0(self, 0x22u);
        sum += CardCheck_Pair_4673b0(self, 0x4bau);
        break;

    case 0x25u:
        sum += CardCheck_Pair_4673b0(self, 0x7f5u);
        break;
    case 0x7f5u:
        sum += CardCheck_Pair_4673b0(self, 0x25u);
        break;

    case 0x28u:
        sum += CardCheck_Pair_4673b0(self, 0x7f8u);
        break;
    case 0x7f8u:
        sum += CardCheck_Pair_4673b0(self, 0x28u);
        break;

    case 0x39u:
        sum += CardCheck_Pair_4673b0(self, 0x76du);
        break;
    case 0x76du:
        sum += CardCheck_Pair_4673b0(self, 0x39u);
        break;

    case 0x3du:
        sum += CardCheck_Pair_4673b0(self, 0x4e1u);
        break;
    case 0x4e1u:
        sum += CardCheck_Pair_4673b0(self, 0x3du);
        break;

    case 0x3fu:
        sum += CardCheck_Pair_4673b0(self, 0x80fu);
        break;
    case 0x80fu:
        sum += CardCheck_Pair_4673b0(self, 0x3fu);
        break;

    case 0x44u:
        sum += CardCheck_Slot_4673b0(self, 2, 0x814u);
        break;
    case 0x814u:
        sum += CardCheck_Slot_4673b0(self, 2, 0x44u);
        break;

    case 0x183u:
        sum += CardCheck_Pair_4673b0(self, 0x953u);
        break;
    case 0x953u:
        sum += CardCheck_Pair_4673b0(self, 0x183u);
        break;

    case 0x185u:
        sum += CardCheck_Pair_4673b0(self, 0x955u);
        break;
    case 0x955u:
        sum += CardCheck_Pair_4673b0(self, 0x185u);
        break;

    case 0x3ebu:
        sum += CardCheck_Pair_4673b0(self, 0x40au);
        break;
    case 0x40au:
        sum += CardCheck_Pair_4673b0(self, 0x3ebu);
        break;

    default:
        break;
    }

    return ((int32_t)sum < (int32_t)limit) ? 1u : 0u;
}
