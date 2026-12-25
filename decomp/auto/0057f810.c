#include "../types/duel.h"

/* in the main phase, a face up card that can be tributed and two monsters to destroy */
GAME_FN(0x57f810, CDECLCALL, uint32_t, CanUse_BlastJuggler,
        (Effect *effect, Effect *cause, uint32_t part)) {
    uint32_t count = 0;

    if (part != 0) return 0;

    uint8_t phase = Duel_Phase;
    uint16_t from = effect->from;
    if (((from ^ phase) & 1) != 0) return 0;    /* its owner must be the player whose turn it is */
    if ((phase & 0xe) != PHASE_MAIN1) return 0;

    uint32_t player = from & 1;
    uint32_t place = (from >> 1) & 0x1f;
    if ((*(uint8_t *)(ADDR(Place_Flags) + player * 0xd44u + place * 0x90u) & 2) == 0) return 0;

    if (CALL(Place_CanTribute, player, player, place) == 0) return 0;

    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0x1c);
    *slot = 0;
    for (;;) {
        uint32_t target_player = *slot & 0xff;
        for (uint32_t target_place = 0; target_place < 5; target_place++) {
            uint32_t target = ((target_place & 0xff) << 8) | target_player;
            if (CALL(Target_BlastJuggler, effect, target) != 0) {
                count++;
                if (count > 1) return 1;
            }
        }
        uint32_t next = *slot + 1;
        *slot = next;
        if ((int32_t)next >= 2) return 0;
    }
}
