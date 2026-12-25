#include "../types/duel.h"

GAME_FN(0x5906b0, CDECLCALL, uint16_t, Run_DarkNecrofear, (Effect *effect)) {
    if ((int)CALL(Grave_FindCopy, effect->player, effect->serial) < 0 ||
        CALL(Field_FindFreeSpellZone, effect->player) == ~0u)
        return 0;
    if (!CALL(Effect_TargetIsThere, effect, 0, 0)) return 0;

    uint32_t spot = CALL(Effect_GetTarget, effect, 0);
    uint32_t player = spot & 0xff;
    uint32_t place = spot >> 8 & 0xff;
    if (player == effect->player) return 0;

    Place *target = PLACE_OF(player, place);
    if (!target->card.id || !target->face_up) return 0;

    uint32_t to = CALL(Field_FindFreeSpellZone, effect->player);
    CALL(Event_PutOnField, effect->player, PLACE_GRAVE, effect->serial, effect->player, to, 1, 0);
    CALL(Place_LinkEquip, effect->player, TABLE_SPOT(effect->player, to & 0xff), TABLE_SPOT(player, place));
    return 0;
}
