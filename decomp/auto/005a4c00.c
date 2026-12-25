#include "../decomp.h"

/* checks a condition for the player, and if set plays card 0x58d effect: calls 0x5ba490 with packed id and clears via 0x5797c0 */
GAME_FN(0x5a4c00, CDECLCALL, uint32_t, sub_5a4c00, (uint32_t player)) {
    if (CALL(Player_HasMark, player, 0x58d) != 0) {
        uint32_t id = CALL(Card_FromKind, 0x58d);
        CALL(sub_5ba490, (id & 0xffff) | (player << 0x1f) | 0x84e0000, 0, 0);
        CALL(sub_5797c0, player, 0x58d, 0);
        return 0;
    }
    return 1;
}
