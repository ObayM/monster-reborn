#include "../types/place_marks.h"

/* finds the fusion mark on a place, or makes one and adds it to the list */
GAME_FN(0x487c70, THISCALL, uint32_t, PlaceMarks_FindOrAddFusion, (PlaceMarks *self, uint32_t player, uint32_t place, uint32_t serial)) {
    uint32_t mark = CALL(PlaceMarks_Find, self, player, place, serial);
    if (mark != 0) {
        return mark;
    }

    uint32_t defense;
    if ((int32_t)place >= 5) {
        defense = 0;
    } else {
        uint32_t offset = place * 0x90u + (player & 1u) * 0xd44u;
        defense = *(uint8_t *)(uintptr_t)(ADDR(Place_Flags) + offset) & 1u;
    }

    uint32_t key = ((defense | 0xfeu) << 8) | (serial & 0xffu);
    key <<= 5;
    key |= place & 0x1fu;
    key <<= 1;
    key |= player & 1u;
    key = (place & 0xffff0000u) | (key & 0xffffu);

    FusionMark *object = NULL;
    uint32_t memory = CALL(Mem_Alloc, 0xb0u);
    if (memory != 0) {
        object = (FusionMark *)CALL(FusionMark_Construct, memory, &key, 0u);
    }

    SharedRef ref;
    ref.obj = NULL;
    ref.vtbl = ADDR(EffectRef_Vtable);
    ref.prev = NULL;
    ref.next = NULL;

    CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), &ref);

    if (object != NULL) {
        ref.obj = object;
        ref.prev = &ref;
        ref.next = &ref;
    }

    CALL(Vector_InsertEffectRefs, &self->marks, self->marks.last, 1u, &ref);

    ref.vtbl = ADDR(EffectRef_Vtable);

    if (ref.next == NULL) {
        return 0;
    }
    if (ref.next == &ref) {
        if (ref.obj != NULL) {
            return VCALL(ref.obj, SCREEN_OBJECT_DELETE, 1u);
        }
        return (uint32_t)(uintptr_t)&ref;
    }
    SharedRef *next = ref.next;
    SharedRef *prev = ref.prev;
    next->prev = prev;
    prev->next = next;
    return (uint32_t)(uintptr_t)prev;
}
