#include "../types/duel.h"

/* Mutant Mindmaster: puts a control mark on itself and its target, then the two monsters swap owners */
GAME_FN(0x586330, CDECLCALL, uint16_t, Run_MutantMindmaster, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t from = effect->from;
    uint32_t player = from & 1;
    uint32_t place = (from >> 1) & 0x1f;
    Place *here = PLACE_OF(player, place);

    if (here->card.id != effect->id)
        return 0;
    if (!here->face_up)
        return 0;

    uint8_t *frame = (uint8_t *)guest_frame();
    if (CALL(Effect_TargetIsThere, effect, 0, frame + 0x0c) == 0)
        return 0;

    uint32_t target = *(uint32_t *)(frame + 0x0c);
    from = effect->from;                /* read again, the call may have changed it */
    player = from & 1;
    place = (from >> 1) & 0x1f;
    here = PLACE_OF(player, place);
    uint32_t target_player = target & 0xff;
    uint32_t target_place = (target >> 8) & 0xff;

    *(uint32_t *)(frame + 0x18) = target_player;

    if (player == target_player)
        return 0;
    if (here->card.id == 0)
        return 0;

    Place *there = PLACE_OF(target_player, target_place);
    if (there->card.id == 0)
        return 0;

    uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;
    CALL(Place_PostMarkDrop, player, place, kind, 1);

    kind = CALL(Card_Kind, effect->id) & 0xffff;
    uint32_t first_link = CALL(Place_PostMarkDrop, target_player, target_place, kind, 1);

    *(uint16_t *)(frame + 0x10) = (uint16_t)target_player;

    uint32_t link_from = (first_link & 0xffff0000u) | effect->id;
    uint32_t here_spot = TABLE_SPOT(player, place);
    uint32_t link = CALL(Event_AddLink, player, link_from, here_spot, (target_player << 8) | LINK_CONTROL_MARK);

    uint32_t swap_player = *(uint32_t *)(frame + 0x18);
    uint32_t back_from = (link & 0xffff0000u) | effect->id;
    uint32_t there_spot = (target_place << 8) | *(uint32_t *)(frame + 0x10);
    CALL(Event_AddLink, swap_player, back_from, there_spot, (player << 8) | LINK_CONTROL_MARK);

    CALL(Field_SwapPlaces, player, here_spot, there_spot);
    return 0;
}
