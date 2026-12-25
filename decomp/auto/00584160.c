#include "../types/duel.h"

/* Destroys the target of this effect if it is a trap; a face-down one is turned up first and covered again if it isn't */
GAME_FN(0x584160, CDECLCALL, uint16_t, Run_DestroyTrap, (uint8_t *effect)) {
    if ((FIELD(uint8_t, effect, 4) & 4) != 0)
        return 0;

    uint32_t spot = (uint32_t)effect;
    if (CALL(Effect_TargetIsThere, effect, 0, &spot) == 0)
        return 0;

    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t offset = place * 0x90u + (player & 1u) * 0xd44u;

    uint32_t kind = (uint32_t)*(uint16_t *)(ADDR(Place_Card) + offset) & 0xfff;
    if (kind == 0)
        return 0;

    if ((*(uint8_t *)(ADDR(Place_Flags) + offset) & 2) != 0) {
        uint32_t type = CALL(Card_Type, kind);
        if ((uint16_t)type != TYPE_TRAP)
            return 0;
        CALL(Place_DestroyBy, effect, player, place);
        return 0;
    }

    CALL(Place_Reveal, player, place, 1);
    CALL(Event_ShowFlip, player, kind);
    CALL(Event_Post, player != 0 ? 0x80f1u : 0xf1u, 0xf, 0, 0);

    uint32_t type = CALL(Card_Type, kind);
    if ((uint16_t)type == TYPE_TRAP && (FIELD(uint8_t, effect, 4) & 0x10) == 0) {
        CALL(Place_DestroyBy, effect, player, place);
        return 0;
    }
    CALL(Place_Reveal, player, place, 0);
    return 0;
}
