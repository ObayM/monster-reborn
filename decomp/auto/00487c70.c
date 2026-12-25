#include "../decomp.h"

typedef struct VsRef VsRef;
struct VsRef {
    uint32_t vtbl;      /* 0x00 */
    uint32_t obj;       /* 0x04 */
    VsRef *next;        /* 0x08 */
    VsRef *prev;        /* 0x0c */
};
_Static_assert(offsetof(VsRef, vtbl) == 0x00 && offsetof(VsRef, obj) == 0x04 &&
               offsetof(VsRef, next) == 0x08 && offsetof(VsRef, prev) == 0x0c, "VsRef");

/* builds a lookup key from the arguments, creates a wrapped object and inserts a ref into a vector */
GAME_FN(0x487c70, THISCALL, uint32_t, PlaceMarks_FindOrAddFusion, (uint8_t *self, uint32_t param2, uint32_t param3, uint32_t param4)) {
    uint32_t r = CALL(PlaceMarks_Find, self, param2, param3, param4);
    if (r != 0) {
        return r;
    }

    uint32_t bVar2;
    if ((int32_t)param3 >= 5) {
        bVar2 = 0;
    } else {
        uint32_t off = param3 * 0x90u + (param2 & 1u) * 0xd44u;
        bVar2 = *(uint8_t *)(uintptr_t)(ADDR(Place_Flags) + off) & 1u;
    }

    uint32_t val = ((bVar2 | 0xfeu) << 8) | (param4 & 0xffu);
    val <<= 5;
    val |= (param3 & 0x1fu);
    val <<= 1;
    val |= (param2 & 1u);
    uint32_t key = (param3 & 0xffff0000u) | (val & 0xffffu);

    uint32_t pool = CALL(Mem_Alloc, 0xb0u);
    uint32_t edi;
    if (pool != 0) {
        edi = CALL(FusionMark_Construct, pool, &key, 0u);
    } else {
        edi = 0;
    }

    VsRef L;
    L.obj = 0;
    L.vtbl = ADDR(SharedRef_EffectVtable);
    L.prev = 0;
    L.next = 0;

    CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), &L);

    if (edi != 0) {
        L.obj = edi;
        L.prev = &L;
        L.next = &L;
    }

    uint32_t pos = FIELD(uint32_t, self, 0xc);
    CALL(Vector_InsertEffectRefs, self + 4, pos, 1u, &L);

    L.vtbl = ADDR(SharedRef_EffectVtable);

    uint32_t nxt = (uint32_t)(uintptr_t)L.next;
    if (nxt == 0) {
        return 0;
    }
    if (L.next == &L) {
        if (L.obj != 0) {
            uint32_t obj = L.obj;
            uint32_t vtbl = FIELD(uint32_t, (void *)(uintptr_t)obj, 0);
            uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0);
            return CALL_THIS(fn, obj, 1u);
        }
        return (uint32_t)(uintptr_t)&L;
    } else {
        VsRef *next = L.next;
        VsRef *prev = L.prev;
        next->prev = prev;
        prev->next = next;
        return (uint32_t)(uintptr_t)prev;
    }
}
