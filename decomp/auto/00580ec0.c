#include "../types/duel.h"

/* Solemn Judgment can stop a spell or trap being used, but not Spiritualism */
GAME_FN(0x580ec0, CDECLCALL, uint32_t, CanUse_SolemnJudgment, (uint32_t effect, uint32_t cause, uint32_t flag)) {
    uint32_t index;
    uint32_t card;
    uint32_t spot;
    uint32_t place;
    uint32_t offset;
    uint32_t kind;
    uint32_t cause_ptr;

    index = flag;
    card = effect;
    if (index != 0)
        return 0;

    index = (index & 0xffff0000u) | (uint32_t)*(uint16_t *)(effect + 2u);
    index = (index >> 6) & 0x3fu;
    if ((int32_t)index < 0x20 || (int32_t)index > 0x22)
        goto check_cause;

    spot = (uint32_t)*(uint16_t *)(effect + 0x10u);
    card = (spot >> 8) & 1u;
    place = (spot >> 9) & 0xfu;
    place *= 144u;
    offset = card * 849u;
    if ((*(uint32_t *)(ADDR(Place_Card) + place + offset * 4u) & 0xfffu) != 0)
        return 1;

check_cause:
    cause_ptr = cause;
    if (cause_ptr == 0)
        return 0;

    /* only the low 16 bits are replaced; the upper half comes from earlier, and differs by incoming path */
    card = (card & 0xffff0000u) | (uint32_t)*(uint16_t *)cause_ptr;
    kind = CALL(Card_Type, card);
    if ((uint16_t)kind < TYPE_TRAP)
        return 0;

    kind = (kind & 0xffff0000u) | (uint32_t)*(uint16_t *)(cause_ptr + 2u);
    if (((uint8_t)kind & 0x3eu) > 0x14u)
        return 0;
    if ((kind & 0x3000u) != 0)
        return 0;

    kind = (kind & 0xffff0000u) | (uint32_t)*(uint16_t *)cause_ptr;
    kind = CALL(Card_Kind, kind);
    return ((uint16_t)kind != KIND_SPIRITUALISM) ? 1u : 0u;
}
