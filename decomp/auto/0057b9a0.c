#include "../types/duel.h"

/* Insect Imitation: offers a monster from the deck one level above the one to be tributed */

/* effect->player, read as a byte */
#define EFFECT_PLAYER(effect) ((uint32_t)(FIELD(uint8_t, effect, 2) & 1))

GAME_FN(0x57b9a0, CDECLCALL, uint32_t, Target_InsectImitation, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t offset = place * 0x90 + (player & 1) * 0xd44;      /* PLACE_OF(player, place) */
    uint32_t kind = FIELD(uint16_t, (void *)ADDR(Place_Card), offset) & 0xfff;

    if (kind == 0)
        return 0;

    if (CALL(Place_CanTribute, EFFECT_PLAYER(effect), player, place) == 0)
        return 0;

    if (CALL(Field_CountFreeZones, EFFECT_PLAYER(effect)) == 0) {
        if (EFFECT_PLAYER(effect) != player)
            return 0;
        if (CALL(Zone_IsUsable, player, place) == 0)
            return 0;
    }

    if (EFFECT_PLAYER(effect) != player) {
        if ((FIELD(uint8_t, (void *)ADDR(Place_Flags), offset) & 2) == 0)   /* not face up */
            return 0;
    }

    if ((uint16_t)CALL(Card_Level, kind) == 0)
        return 0;

    uint32_t level = CALL(Card_Level, kind) & 0xffff;
    uint32_t result = CALL(Selection_Build, EFFECT_PLAYER(effect), 0x526 /* KIND_INSECT_IMITATION */, level + 1);
    if ((int32_t)result > 0)
        return 1;

    return 0;
}
