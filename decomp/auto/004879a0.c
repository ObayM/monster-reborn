#include "../decomp.h"

typedef struct VSRef VSRef;
struct VSRef {
    uint32_t vtbl;   /* 0x00 */
    void **obj;      /* 0x04 */
    VSRef *next;     /* 0x08 */
    VSRef *prev;     /* 0x0c */
};
_Static_assert(offsetof(VSRef, vtbl) == 0 && offsetof(VSRef, obj) == 4 &&
               offsetof(VSRef, next) == 8 && offsetof(VSRef, prev) == 0xc, "VSRef");

typedef struct ListOwner ListOwner;
struct ListOwner {
    uint32_t field_00; /* 0x00 */
    uint32_t vec;      /* 0x04 */
    uint32_t field_08; /* 0x08 */
    uint32_t pos;      /* 0x0c */
};
_Static_assert(offsetof(ListOwner, vec) == 4 && offsetof(ListOwner, pos) == 0xc, "ListOwner");

/* Marks a card as picked for a tribute, unless it is marked already. */
GAME_FN(0x4879a0, THISCALL, void, PlaceMarks_AddTribute, (ListOwner *self, uint32_t player, uint32_t place, uint32_t index)) {
    if (CALL(PlaceMarks_Find, self, player, place, index) != 0)
        return;

    uint32_t spot = place + index;
    uint32_t side = player & 1;
    uint32_t defense;
    if ((int32_t)spot < 5) {
        uint32_t flags_addr = ADDR(Place_Flags) + 0xd44u * side + 0x90u * spot;
        defense = *(const uint8_t *)flags_addr & 1;
    } else {
        defense = 0;
    }
    uint32_t packed = (((defense | 0xfffeu) << 13) | (spot & 0x1f)) << 1 | side;
    uint32_t mark_param = (index & 0xffff0000u) | (packed & 0xffffu);

    uint32_t memory = CALL(Mem_Alloc, 0xf4);
    uint32_t mark = 0;
    if (memory != 0)
        mark = CALL(TributeMark_Construct, memory, &mark_param, 0);

    VSRef ref;
    ref.obj = NULL;
    ref.vtbl = ADDR(EffectRef_Vtable);
    ref.prev = NULL;
    ref.next = NULL;
    CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), &ref);
    if (mark != 0) {
        ref.obj = (void **)mark;
        ref.prev = &ref;
        ref.next = &ref;
    }
    CALL(Vector_InsertEffectRefs, &self->vec, self->pos, 1, &ref);

    ref.vtbl = ADDR(EffectRef_Vtable);
    if (ref.next != NULL) {
        if (ref.next == &ref) {
            if (ref.obj != NULL) {
                CALL_THIS(((uint32_t *)*ref.obj)[0], ref.obj, 1);
            }
        } else {
            VSRef *next = ref.next;
            VSRef *prev = ref.prev;
            next->prev = prev;
            prev->next = next;
        }
    }
}
