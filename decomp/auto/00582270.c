#include "../types/duel.h"

/* Whether Michizure can be used: it only answers certain effects, and the card it finds must be a monster. */
GAME_FN(0x582270, CDECLCALL, uint32_t, CanUse_Michizure, (Effect *effect)) {
    uint32_t value = ((uint32_t)FIELD(uint16_t, effect, 0x12) << 16) | (uint32_t)FIELD(uint16_t, effect, 0x10);
    uint32_t kind = effect->index;

    if (kind != KIND_SUMMONED_SKULL && kind != KIND_GEM_KNIGHT_GARNET)
        return 0;
    if ((value & 0x1e00) > 0x800)
        return 0;
    if (value & 0x400000)
        return 0;
    if ((value & 0x3c0000) != 0x380000)
        return 0;

    uint32_t location = CALL(Card_FindLocation, value & 0xff);
    Card card = *(Card *)CALL(Card_At, location & 0xff, (location >> 8) & 0xff, location >> 16);

    if (card.owner != effect->player)
        return 0;
    return CALL(Card_IsMonster, card.id) != 0;
}
