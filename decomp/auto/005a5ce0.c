#include "../cards.h"

/* throws a die for each card 569790 finds and gives the monsters with that level (6 stands for more) to 5777f0 */
GAME_FN(0x5a5ce0, CDECLCALL, uint32_t, Dice_5a5ce0, (uint32_t player))
{
    uint32_t any = CALL_CDECL(0x569d90, 1, 1, 0);
    any += CALL_CDECL(0x569d90, 0, 1, 0);
    if (!any) return 1;
    for (; ENDING < 5; ENDING_STEP(ENDING + 1)) {
        uint32_t i = ENDING + 5, id = ID(PLACE(player, i)), places = 0, thrown;
        if (!CALL_CDECL(0x569790, player, i, 0x600)) continue;
        thrown = CALL_CDECL(0x5bddb0, 6) + 1;
        CALL_CDECL(0x578390, player, id, i);
        send_message(player ? 0x80e4 : 0xe4, thrown, i, 0);
        for (uint32_t p = 0; p < 2; p++)
            for (uint32_t k = 0; k < 5; k++) {
                uint8_t *there = PLACE(p, k);
                if (!ID(there) || !(there[6] & 2)) continue;
                uint32_t level = CALL_CDECL(0x4026c0, ID(there)) & 0xffff;
                if ((level > 6 ? 6 : level) == thrown) places |= 1u << (p * 16 + k);
            }
        CALL_CDECL(0x5777f0, player, id, places);
    }
    return 1;
}
