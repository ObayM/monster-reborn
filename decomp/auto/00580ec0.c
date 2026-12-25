#include "../types/duel.h"

/* Solemn Judgment can stop a spell or trap being used, but not Spiritualism */
GAME_FN(0x580ec0, CDECLCALL, uint32_t, CanUse_SolemnJudgment, (Effect *effect, Effect *cause, uint32_t flag)) {
    uint32_t card = (uint32_t)effect;
    uint32_t type;

    if (flag != 0)
        return 0;

    /* triggers 0x20 to 0x22: the card being answered lies on the table, so its place is looked at */
    if (effect->index >= 0x20 && effect->index <= 0x22) {
        uint32_t spot = (uint16_t)effect->value;
        uint32_t player = spot >> 8 & 1;
        uint32_t place = spot >> 9 & 0xf;

        card = player;
        if (PLACE_OF(player, place)->card.id != 0)
            return 1;
    }

    if (!cause)
        return 0;

    /* only the low 16 bits are replaced; the upper half comes from earlier, and differs by incoming path */
    type = CALL(Card_Type, (card & 0xffff0000u) | cause->id);
    if ((uint16_t)type < TYPE_TRAP)
        return 0;
    if (cause->place > PLACE_FIELD)
        return 0;
    if (cause->part != 0)
        return 0;

    return (uint16_t)CALL(Card_Kind, (type & 0xffff0000u) | cause->id) != KIND_SPIRITUALISM;
}
