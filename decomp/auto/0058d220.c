#include "../types/events.h"

GAME_FN(0x58d220, CDECLCALL, uint16_t, Run_MagicArmShield, (Effect *effect, Effect *cause)) {
    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    if (effect->negated) return 0;

    uint8_t step = Ask_RunStep;
    if (step == 0x7f) {
        CALL(Question_FinishFight, 1);
        return 0;
    }
    if (step != 0x80) return 0;

    if (CALL(CanUse_MirrorForce, effect, cause, 0) == 0) return 0;

    uint8_t duel_flags = GAME_VAR(uint8_t, ADDR(Duel_Flags));
    if (duel_flags & (1 << DUEL_FLAG_IN_DAMAGE)) return 0;
    if (!(duel_flags & (1 << DUEL_FLAG_ATTACK_DECLARED))) return 0;

    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0) return 0;
    if (CALL(Target_OtherAttacker, effect, target) == 0) return 0;

    uint32_t player = effect->player;
    uint32_t free_zone = CALL(Field_FindFreeZone, player);
    uint32_t spot = ((free_zone & 0xff) << 8) | player;

    volatile uint32_t *spot_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x10);
    uint32_t fresh_player = effect->player;
    *spot_slot = spot;
    uint16_t card_id = effect->id;

    CALL(Event_AddLink, fresh_player, card_id, target, (player << 8) | LINK_MARK);

    uint32_t moved_to = *spot_slot;
    uint32_t move_player = effect->player;
    CALL(Place_MoveTo, move_player, target, moved_to);

    uint32_t value_lo = FIELD(uint8_t, effect, 0x10);
    uint32_t value_hi = FIELD(uint8_t, effect, 0x11);
    if (CALL(Monster_CanAttack, value_lo, value_hi, 0) == 0) return 0;

    uint32_t event_player = effect->player;
    uint32_t attacker_place = (moved_to >> 8) & 0xff;
    uint32_t event_place = FIELD(uint8_t, effect, 0x11);
    uint32_t event_number = (event_player == 0 ? 0x8000 : 0) | EVENT_ATTACK;
    CALL(Event_Post, event_number, event_place, attacker_place, event_player + 1);

    return 0x7f;
}
