#include "../types/duel.h"

/* Monster Reborn: special summons a monster from a graveyard */
GAME_FN(0x5886c0, CDECLCALL, uint16_t, Run_MonsterReborn, (Effect *effect, uint32_t arg2)) {
    if (effect->negated)
        return 0;

    uint32_t step = (uint32_t)Ask_RunStep;
    if (step == 0x7f) {
        uint32_t player = effect->player;
        uint32_t spot = (uint32_t)Ask_RunCount << 8 | player;
        return CALL(Event_AddLink, player, effect->id, spot, LINK_CONTROL_MARK) & 0xffff0000;
    }
    if (step != 0x80)
        return (step - 0x80) & 0xffff0000;

    uint32_t usable = CALL(Effect_CanActivate, effect, arg2, 0);
    if (usable == 0)
        return 0;
    if (effect->target_count != 2)
        return usable & 0xffff0000;

    /* the monster to bring back; bit 12 of its card word says whose graveyard it lies in */
    Card picked;
    picked.word = (uint32_t)effect->targets[1] << 16 | effect->targets[0];
    uint32_t owner = picked.owner;

    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0x08u); /* arg2's slot, reused to hold the card word */
    *slot = picked.word;

    uint32_t zone = CALL(Field_FindFreeZone, effect->player);
    picked.word = *slot;
    GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)((zone & 0xff) << 8 | (uint32_t)Ask_RunStep);

    if (CALL(Grave_FindCard, picked.owner, slot) != 0) {
        uint32_t asked = CALL(Summon_SpecialAsk, effect->player, slot, 1, 0x20, 0x0e, owner);
        return (asked & 0xffff0000) | 0x7f;
    }
    return 0x7f;
}
