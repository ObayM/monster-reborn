#include "../types/events.h"

/* equips the effect's card to its target */
GAME_FN(0x584500, CDECLCALL, uint32_t, Run_Equip, (Effect *effect)) {
    if (PLACE_OF(effect->player, effect->place)->card.id != effect->id)
        return 0;

    uint32_t target = (uint32_t)(uintptr_t)effect;  /* Effect_TargetIsThere replaces it with the target's place */
    if (CALL(Effect_TargetIsThere, effect, 0, &target) == 0) {
        FIELD(uint8_t, effect, 4) |= 8;
        return 0;
    }
    if (CALL(Target_Equip, effect, target) == 0) {
        FIELD(uint8_t, effect, 4) |= 8;
        return 0;
    }

    uint32_t type = CALL(Card_Type, effect->id);
    if ((uint16_t)type == TYPE_TRAP && (effect->flags & 4)) {
        effect->flags |= 8;
        return type & 0xffff0000u;
    }

    CALL(Place_LinkEquip, effect->player, TABLE_SPOT(effect->player, effect->place), target);

    uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;
    if (kind != KIND_7_COMPLETED && kind != KIND_SCROLL_OF_BEWITCHMENT)
        return 0;

    uint16_t from = effect->from;
    uint32_t posted = CALL(Event_Post, (uint32_t)from << 15 | EVENT_SET_VALUE,
                           (from >> 1) & 0x1f, effect->targets[1], 0);
    return posted & 0xffff0000u;
}
