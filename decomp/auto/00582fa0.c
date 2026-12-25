#include "../types/duel.h"

/* Whether the player can use Bazoo to banish cards from the graveyards */
GAME_FN(0x582fa0, CDECLCALL, uint32_t, CanUse_Bazoo, (Effect *effect, uint32_t unused, int32_t arg)) {
    uint32_t word;
    uint32_t side;
    (void)unused;

    if (arg != 0)
        return 0;

    side = effect->player;
    if (CALL(Player_CanBanishGrave, side) == 0)
        return 0;

    word = effect->from;
    side = word & 1;
    if ((*(const uint8_t *)(ADDR(Place_FlagsHigh) + side * 0xd44 + ((word >> 1) & 0x1f) * 0x90) & 2) == 0)
        return 0;

    if (CALL(Player_HasMark, side, KIND_SPIRIT_ELIMINATION) != 0) {
        return (int32_t)CALL(Field_CountMonsters, side) > 1;
    }

    return (int32_t)CALL(Selection_Build, side, CALL(Card_Kind, effect->id, 0), 0) > 0;
}
