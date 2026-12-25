#include "../cards.h"

/* after a direct attack or a fight, once: what cards 0x427 (578bb0) and 0x42a (500 points each) do */
GAME_FN(0x5a1e50, CDECLCALL, uint32_t, AfterFight_5a1e50, (uint32_t player))
{
    uint32_t side = GAME_VAR(uint32_t, 0xa57840) >> 1 & 1;
    if (GAME_VAR(uint8_t, 0xa57840) & 0x10) return 1;
    GAME_VAR(uint16_t, 0xa57840) |= 0x10;
    if (CALL(Monster_IgnoresSpells, player, GAME_VAR(uint32_t, 0xa57840) >> 8 & 7)) return 1;
    int n = CALL(Field_CountActive, side, 0x427);
    if (n > 0) {
        send_message(side ? 0x801e : 0x1e, 0x427, 0, 0);
        CALL(sub_578bb0, player, n, 1);
    }
    n = CALL(Field_CountActiveBoth, 0x42a);
    if (n > 0) {
        send_message(player ? 0x801e : 0x1e, 0x42a, 1, 0);
        CALL(sub_578460, player, n * 500);
    }
    return 1;
}
