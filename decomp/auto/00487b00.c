#include "../types/duel.h"
#include "../types/place_marks.h"

/* Marks a card as picked for a tribute; if it is marked already, lets that mark run to its end. */
GAME_FN(0x487b00, THISCALL, void, PlaceMarks_AddOrReleaseTribute, (PlaceMarks *self, uint32_t player, uint32_t place, uint32_t index)) {
    uint32_t found = CALL(PlaceMarks_Find, self, player, place, index);
    if (found != 0) {
        VCALL((void *)found, PLACEMARK_RELEASE);
        return;
    }

    uint32_t spot = place + index;
    uint32_t defense = 0;
    if ((int32_t)spot < 5)
        defense = PLACE_OF(player, spot)->defense;

    uint32_t spot_id = (((defense | 0xfffeu) << 13) | (spot & 0x1f)) << 1 | (player & 1u);
    uint32_t key = (index & 0xffff0000u) | (spot_id & 0xffffu);

    uint32_t mark = 0;
    uint32_t memory = CALL(Mem_Alloc, 0xf4);
    if (memory != 0)
        mark = CALL(TributeMark_Construct, memory, &key, 1);

    SharedRef ref;
    ref.vtbl = ADDR(EffectRef_Vtable);
    ref.obj = NULL;
    ref.prev = NULL;
    ref.next = NULL;
    CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), &ref);
    if (mark != 0) {
        ref.obj = (void *)mark;
        ref.prev = &ref;
        ref.next = &ref;
    }
    CALL(Vector_InsertEffectRefs, &self->marks, self->marks.last, 1, &ref);

    ref.vtbl = ADDR(EffectRef_Vtable);
    if (ref.next != NULL) {
        if (ref.next == &ref) {
            if (ref.obj != NULL)
                VCALL(ref.obj, SCREEN_OBJECT_DELETE, 1);
        } else {
            ref.next->prev = ref.prev;
            ref.prev->next = ref.next;
        }
    }
}
