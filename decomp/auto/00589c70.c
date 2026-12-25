#include "../types/duel.h"

/* Tailor of the Fickle: the chosen equip card may jump from its monster to the other chosen one */
GAME_FN(0x589c70, CDECLCALL, uint16_t, Run_TailorOfTheFickle, (Effect *effect, Effect *equip_card)) {
    uint8_t *frame;
    uint32_t ok;
    uint32_t equip_spot;
    uint32_t monster_spot;
    uint32_t equip_player;
    uint32_t equip_place;
    uint32_t monster_player;
    uint32_t monster_place;
    uint32_t own_spot;
    uint8_t state_flags;

    if (effect->negated)
        return 0;

    frame = (uint8_t *)guest_frame();

    ok = CALL(Effect_TargetIsThere, effect, 0, frame + 0x10);
    if (ok == 0)
        return 0;

    ok = CALL(Effect_TargetIsThere, effect, 1, frame + 0x14);
    if (ok == 0)
        return 0;

    /* both targets must still be there; the calls left their spots in the frame */
    equip_spot = *(volatile uint32_t *)(frame + 0x10);
    monster_spot = *(volatile uint32_t *)(frame + 0x14);

    equip_player = equip_spot & 0xffu;
    equip_place = (equip_spot >> 8) & 0xffu;
    monster_player = monster_spot & 0xffu;
    monster_place = (monster_spot >> 8) & 0xffu;

    ok = CALL(Target_TailorOfTheFickle, effect, equip_spot);
    if (ok == 0)
        return 0;

    ok = CALL(Place_EquipFits, equip_player, equip_place, monster_player, monster_place);
    if (ok == 0)
        return 0;

    ok = CALL(Place_AttachedTo, equip_player, equip_place);
    if ((ok & 0xffffu) == monster_spot)
        return 0;

    state_flags = *(volatile uint8_t *)(ADDR(Place_State) + equip_place * 0x90u + (equip_player & 1u) * 0xd44u);
    if ((state_flags & (1 << PLACE_FLAG_IN_USE)) == 0)
        goto move_link;

    ok = CALL(Place_AttachedTo, equip_player, equip_place);
    if ((ok & 0xffffu) != 0xffffu)
        goto move_link;

    /* the equip card's own place, as the effect records it */
    own_spot = *(volatile uint16_t *)((uint8_t *)equip_card + 2);
    if (equip_player != (own_spot & 1u))
        return 0;
    if (equip_place != ((own_spot >> 1) & 0x1fu))
        return 0;

    *(volatile uint16_t *)((uint8_t *)equip_card + 6) = *(volatile uint16_t *)((uint8_t *)effect + 8);
    return 0;

move_link:
    CALL(Place_MoveLinkTo, equip_spot, monster_spot);
    return 0;
}
