#include "../types/duel.h"

/* Acid Trap Hole: only a face down monster in attack position is a valid target */
GAME_FN(0x57ad50, CDECLCALL, uint32_t, Target_AcidTrapHole, (uint32_t unused, uint32_t target)) {
    uint32_t place = (target >> 8) & 0xff;
    uint32_t player = target & 1;
    uint16_t flags;

    if (place >= PLACE_SPELL) {
        return 0;
    }

    flags = *(uint16_t *)(ADDR(Place_Flags) + place * 0x90 + player * 0xd44);
    if (flags & 2) {        /* face up */
        return 0;
    }
    return flags & 1;       /* defense position */
}
