#include "../decomp.h"

/* Looks up an existing object; if absent, builds a 16-bit key, allocates a 0xf4-byte object,
   wraps it in a shared reference and inserts it into the vector at this+4 */
typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl;   /* 0x00 */
    void *obj;       /* 0x04 */
    SharedRef *next; /* 0x08 */
    SharedRef *prev; /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0 && offsetof(SharedRef, obj) == 4 &&
               offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 12, "SharedRef");

GAME_FN(0x487b00, THISCALL, void, PlaceMarks_AddOrReleaseTribute, (uint32_t self, uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t found_addr = CALL(PlaceMarks_Find, self, p1, p2, p3);
    if (found_addr != 0) {
        uint32_t *found = (uint32_t *)found_addr;
        void *vtbl = *(void **)found;
        CALL_THIS(((uint32_t *)vtbl)[5], found);
        return;
    }

    int32_t sum = (int32_t)(p2 + p3);
    uint32_t bit = 0;
    if (sum < 5) {
        uint32_t addr = ADDR(Place_Flags) + (p1 & 1u) * 0xd44u + (uint32_t)sum * 0x90u;
        bit = (uint32_t)*(uint8_t *)addr & 1u;
    }

    uint32_t w = bit | 0xfffeu;
    w = (w << 13) | ((uint32_t)sum & 0x1fu);
    w = (w << 1) | (p1 & 1u);
    uint32_t slot = (p3 & 0xffff0000u) | (w & 0xffffu);

    uint32_t alloc = CALL(Mem_Alloc, 0xf4u);
    void *obj = 0;
    if (alloc != 0) {
        obj = (void *)CALL(TributeMark_Construct, alloc, (uint32_t)&slot, 1u);
    }

    SharedRef ref;
    ref.obj = 0;
    ref.vtbl = ADDR(SharedRef_EffectVtable);
    ref.prev = 0;
    ref.next = 0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), (uint32_t)&ref);
    if (obj != 0) {
        ref.obj = obj;
        ref.prev = &ref;
        ref.next = &ref;
    }

    CALL(Vector_InsertEffectRefs, self + 4u, *(uint32_t *)(self + 0xcu), 1u, (uint32_t)&ref);

    ref.vtbl = ADDR(SharedRef_EffectVtable);
    if (ref.next != 0) {
        if (ref.next == &ref) {
            if (ref.obj != 0) {
                void *vtable = *(void **)ref.obj;
                CALL_THIS(*(uint32_t *)vtable, ref.obj, 1u);
            }
        } else {
            ref.next->prev = ref.prev;
            ref.prev->next = ref.next;
        }
    }
}
