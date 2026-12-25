#include "../types/duel.h"

/* like Place_CountAttached, but a monster that ignores spells isn't touched by spell cards */
GAME_FN(0x56d740, CDECLCALL, uint32_t, Place_CountAffecting, (uint32_t player, uint32_t place, uint32_t kind)) {
    uint32_t id = CALL(Card_FromKind, kind);
    if ((uint16_t)CALL(Card_Type, id) == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0;
    return CALL(Place_CountAttached, player, place, kind);
}
