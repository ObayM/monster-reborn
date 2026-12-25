#include "../types/duel.h"

/* the cocoon goes to the spell zone, and its summon needs a free monster zone */
GAME_FN(0x57f2f0, CDECLCALL, uint32_t, CanUse_CocoonOfEvolution, (Effect *effect, uint32_t cause, int32_t part))
{
    uint32_t slot;
    uint32_t id;
    (void)cause;

    if (part == 0) return 0;

    slot = (uint32_t)FIELD(uint8_t, effect, 2) & 1;
    if ((GAME_VAR(uint32_t, ADDR(Player_State) + slot * 0xd44) & 0x20000) != 0) return 0;

    if (CALL(Field_CountFreeZones, slot) == 0) return 0;

    slot = (uint32_t)FIELD(uint8_t, effect, 2) & 1;
    id = effect->id;
    return (CALL(Field_HasRoomForSpell, slot, id) != 0) ? 1u : 0u;
}
