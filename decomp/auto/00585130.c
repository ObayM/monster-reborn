#include "../cards.h"

/* Tremendous Fire: 1000 damage to the other player, 500 to the one who played it */
GAME_FN(0x585130, CDECLCALL, uint16_t, Run_TremendousFire, (uint8_t *cmd)) {
    if (FIELD(uint8_t, cmd, 4) & 4)
        return 0;

    uint32_t player = FIELD(uint8_t, cmd, 2) & 1;
    CALL(Player_TakeDamage, 1u - player, 1000);
    player = FIELD(uint8_t, cmd, 2) & 1;   /* read again, the first call may have changed it */
    CALL(Player_TakeDamage, player, 500);
    return 0;
}
