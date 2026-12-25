#include "../types/duel.h"

/* Can be used by the player whose turn it is, in main phase 1, on a face-up card whose effect is ready */
GAME_FN(0x57f9f0, CDECLCALL, uint32_t, CanUse_Milla,
        (Effect *effect, uint32_t cause, uint32_t part)) {
    (void)cause;

    if (part != 0)
        return 0;

    uint8_t phase = Duel_Phase;
    uint16_t from = effect->from;

    if ((((uint8_t)from ^ phase) & 0x01) != 0)
        return 0;
    if ((phase & 0x0e) != PHASE_MAIN1)
        return 0;

    uint32_t offset = ((uint32_t)from & 0x01) * 0x0d44
                    + (((uint32_t)from >> 1) & 0x1f) * 0x0090;
    uint16_t flags = *(uint16_t *)((uint8_t *)&Place_Flags + offset);

    if ((flags & 0x02) == 0)
        return 0;
    return ((uint32_t)flags >> 9) & 0x01;
}
