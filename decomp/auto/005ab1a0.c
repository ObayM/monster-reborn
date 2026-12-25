#include "../types/duel.h"

/* Can Great Moth be special summoned: looks for a Petit Moth whose cocoon is old enough,
 * first among this player's monster zones, then (if there is a free zone) among the other player's */
GAME_FN(0x5ab1a0, CDECLCALL, uint32_t, Summon_CheckGreatMoth, (uint32_t player, uint32_t card_id)) {
    /* an effect standing for the card in this player's hand */
    Effect effect;
    effect.id = (uint16_t)card_id;
    FIELD(uint32_t, &effect, 0x06) = 0;
    FIELD(uint32_t, &effect, 0x0a) = 0;
    FIELD(uint32_t, &effect, 0x0e) = 0;
    FIELD(uint16_t, &effect, 0x12) = 0;
    FIELD(uint32_t, &effect, 0x02) = 0;
    effect.from = (uint16_t)(PLACE_HAND << 1 | (player & 1));

    uint32_t zone;
    for (zone = 0; zone <= 4; zone++) {
        uint32_t spot = ((zone & 0xff) << 8) | (player & 0xff);
        if (CALL(Target_GreatMoth, &effect, spot)) {
            if (CALL(Field_CountFreeZones, player))
                return 1;
            if (CALL(Zone_IsUsable, player, zone))
                return 1;
        }
    }

    if (CALL(Field_CountFreeZones, player)) {
        uint32_t other = (1 - (player & 0xff)) & 0xff;
        for (zone = 0; zone <= 4; zone++) {
            uint32_t spot = ((zone & 0xff) << 8) | (other & 0xff);
            if (CALL(Target_GreatMoth, &effect, spot))
                return 1;
        }
    }

    return 0;
}
