#include "../types/duel.h"

/* Mutant Mindmaster: puts a control mark on itself and its target, then the two monsters swap owners */
GAME_FN(0x586330, CDECLCALL, uint16_t, Run_MutantMindmaster, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t from = effect->from;
    uint32_t side = from & 1u;
    uint32_t place = (from >> 1) & 0x1fu;
    uint32_t offset = side * 0xd44u + place * 0x90u;

    if ((FIELD(uint32_t, (void *)ADDR(Place_Card), offset) & 0xfffu) != effect->id)
        return 0;
    if ((FIELD(uint8_t, (void *)ADDR(Place_Card), offset + 6u) & 0x02u) == 0)
        return 0;

    uint8_t *frame = (uint8_t *)guest_frame();
    if ((int32_t)CALL(Effect_TargetIsThere, effect, 0, (void *)(frame + 0x0c)) == 0)
        return 0;

    uint32_t target = *(uint32_t *)(frame + 0x0c);
    from = effect->from;
    side = from & 1u;
    place = (from >> 1) & 0x1fu;
    uint32_t target_side = target & 0xffu;
    uint32_t target_place = (target >> 8) & 0xffu;

    *(uint32_t *)(frame + 0x18) = target_side;

    if (side == target_side)
        return 0;

    offset = side * 0xd44u + place * 0x90u;
    if ((FIELD(uint32_t, (void *)ADDR(Place_Card), offset) & 0xfffu) == 0)
        return 0;

    offset = (target_side & 1u) * 0xd44u + target_place * 0x90u;
    if ((FIELD(uint32_t, (void *)ADDR(Place_Card), offset) & 0xfffu) == 0)
        return 0;

    uint32_t kind = CALL(Card_Kind, effect->id) & 0xffffu;
    CALL(Place_PostMarkDrop, side, place, kind, 1u);

    kind = CALL(Card_Kind, effect->id) & 0xffffu;
    uint32_t first_link = CALL(Place_PostMarkDrop, target_side, target_place, kind, 1u);

    *(uint16_t *)(frame + 0x10) = (uint16_t)target_side;

    uint32_t link_from = (first_link & 0xffff0000u) | effect->id;
    uint32_t here_spot = (place << 8) | side;
    uint32_t mark1 = (target_side << 8) | LINK_CONTROL_MARK;
    uint32_t link = CALL(Event_AddLink, side, link_from, here_spot, mark1);

    uint32_t swap_player = *(uint32_t *)(frame + 0x18);
    uint32_t link_from2 = (link & 0xffff0000u) | effect->id;
    uint32_t there_spot = (target_place << 8) | *(uint32_t *)(frame + 0x10);
    uint32_t mark2 = (side << 8) | LINK_CONTROL_MARK;
    CALL(Event_AddLink, swap_player, link_from2, there_spot, mark2);

    CALL(Field_SwapPlaces, side, here_spot, there_spot);
    return 0;
}
