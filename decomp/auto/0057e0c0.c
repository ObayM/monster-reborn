#include "../types/duel.h"

/* how fast a spell or trap can answer: counter traps and quick-play spells go first */
GAME_FN(0x57e0c0, CDECLCALL, uint32_t, Card_SpellSpeed, (uint32_t card)) {
    CALL(Card_Kind, card);
    uint32_t type = CALL(Card_Type, card) & 0xffff;
    CALL(Card_Frame, card);
    uint32_t icon = CALL(Card_SpellIcon, card) & 0xffff;    /* 1 counter, 5 quick-play */

    if (type == TYPE_TRAP)
        return icon == 1 ? 3 : 2;
    if (type == TYPE_SPELL)
        return icon == 5 ? 2 : 1;

    uint32_t kind = CALL(Card_Kind, card) & 0xffff;
    if ((int32_t)kind > KIND_BREAKER_THE_MAGICAL_WARRIOR)
        return kind == KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE ? 2 : 1;
    if (kind == KIND_BREAKER_THE_MAGICAL_WARRIOR || kind == KIND_KURIBOH)
        return 2;
    if ((int32_t)kind <= KIND_LABYRINTH_TANK)
        return 1;
    if ((int32_t)kind <= KIND_LEGENDARY_KNIGHT_HERMOS)
        return 2;
    return 1;
}
