#include "../types/duel.h"

/* removes every mark at a place that points at the given target */
GAME_FN(0x56aca0, CDECLCALL, uint32_t, Place_RemoveMarksFrom, (uint32_t spot, uint32_t target, int32_t keep_going)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    Place *self = PLACE_OF(player, place);

    /* the original leaves stray values in eax; the return value mirrors them */
    uint32_t leftover = place * 0x90;

    if (self->link_count == 0) return leftover;

    for (int32_t index = 0; index < (int32_t)self->link_count; ) {
        uint8_t kind = self->links[index].type;
        uint16_t from = self->link_from[index];

        leftover = (leftover & 0xffffff00u) | kind;

        if (kind == LINK_MARK || (kind >= LINK_LASTING_MARK && kind <= LINK_CONTROL_MARK)) {
            uint16_t wanted = from & 0xe000;
            leftover = wanted;
            if (wanted == 0) wanted = from;

            if (wanted == (uint16_t)target) {
                CALL(Place_RemoveLink, player, place, index);
                leftover = (uint32_t)keep_going;
                if (keep_going == 0) return leftover;
                continue;   /* the removed link was replaced, look at this slot again */
            }
        }
        index++;
    }
    return leftover;
}
