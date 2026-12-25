#include "../types/duel.h"

/* a face up monster on the other side that isn't the one named by the effect */
GAME_FN(0x57b0e0, CDECLCALL, uint32_t, Target_OtherAttacker, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t byte_offset;
    uint32_t result;

    if (place >= 5)
        return 0;

    if ((uint32_t)(FIELD(uint8_t, effect, 2) & 1) == player)
        return 0;

    byte_offset = (player & 1) * 3396 + place * 144;

    if ((FIELD(uint32_t, (void *)ADDR(Place_Card), byte_offset) & 0xfff) == 0)
        return 0;

    result = CALL(Place_CanBeTargeted, player, place);
    if (result == 0)
        return 0;

    if ((uint16_t)spot == FIELD(uint16_t, effect, 0x10))
        return 0;

    return ((uint32_t)FIELD(uint8_t, (void *)ADDR(Place_Flags), byte_offset) >> 1) & 1;
}
