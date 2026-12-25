#include "../types/duel.h"

/* Inspection: only in the other player's standby phase, if its owner has over 500 life points and the other player holds a card */
GAME_FN(0x581cd0, CDECLCALL, uint32_t, CanUse_Inspection, (Effect *effect)) {
    uint16_t from = effect->from;

    if ((from & 0x3000) != 0x1000)      /* only the lasting effect (part 1) asks this */
        return 1;

    uint8_t phase = Duel_Phase;
    if ((phase & 0xe) != 2)             /* 2 = PHASE_STANDBY in bits 1 to 3 */
        return 0;
    if (((from ^ phase) & 1) == 0)      /* the card belongs to the turn player */
        return 0;

    uint32_t player = from & 1;
    if (*(uint16_t *)((uint8_t *)ADDR(Player_LifePoints) + player * 0xd44) <= 0x1f4u)
        return 0;

    uint32_t turn_player = (0xffffffffu - player) & 1;
    if (*(uint8_t *)((uint8_t *)ADDR(Player_HandCount) + turn_player * 0xd44) == 0)
        return 0;

    return 1;
}
