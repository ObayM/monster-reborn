#include "../types/duel.h"

/* a target can be picked if it holds a trap, or if it lies face down and isn't a monster */
GAME_FN(0x579bc0, CDECLCALL, uint32_t, Target_TrapOrFaceDown, (uint32_t effect, uint32_t target)) {
    uint32_t player = target & 1;
    uint32_t place = (target >> 8) & 0xff;
    uint32_t spot = 3396 * player + 144 * place;
    uint32_t card = *(uint16_t *)(ADDR(Place_Card) + spot) & 0xfff;

    if (card == 0) return 0;
    if ((int32_t)place < 5) return 0;
    if ((int32_t)place >= 10) return 0;

    if (*(uint8_t *)(ADDR(Place_Flags) + spot) & 2) {
        uint32_t type = CALL(Card_Type, card);
        return ((type & 0xffff) == TYPE_TRAP) ? 1 : 0;
    }
    return (CALL(Card_IsMonster, card) == 0) ? 1 : 0;
}
