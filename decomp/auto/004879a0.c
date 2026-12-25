#include "../decomp.h"

/* Inserts a newly created shared-reference item into the list embedded at self+4. */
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

GAME_FN(0x4879a0, THISCALL, void, PlaceMarks_AddTribute, (ListOwner *self, uint32_t param_2, uint32_t param_3, uint32_t param_4)) {
    if (CALL(PlaceMarks_Find, self, param_2, param_3, param_4) != 0)
        return;

    uint32_t u = param_3 + param_4;
    uint32_t a = param_2 & 1;
    uint32_t v;
    if ((int32_t)u < 5) {
        uint32_t addr = ADDR(Place_Flags) + 0xd44u * a + 0x90u * u;
        v = *(const uint8_t *)addr & 1;
    } else {
        v = 0;
    }
    uint32_t w = (((v | 0xfffeu) << 13) | (u & 0x1f)) << 1 | a;
    uint32_t p4 = (param_4 & 0xffff0000u) | (w & 0xffffu);

    uint32_t alloc = CALL(Mem_Alloc, 0xf4);
    uint32_t obj = 0;
    if (alloc != 0)
        obj = CALL(TributeMark_Construct, alloc, &p4, 0);

    VSRef S;
    S.obj = NULL;
    S.vtbl = ADDR(EffectRef_Vtable);
    S.prev = NULL;
    S.next = NULL;
    CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), &S);
    if (obj != 0) {
        S.obj = (void **)obj;
        S.prev = &S;
        S.next = &S;
    }
    CALL(Vector_InsertEffectRefs, &self->vec, self->pos, 1, &S);
    S.vtbl = ADDR(EffectRef_Vtable);
    if (S.next != NULL) {
        if (S.next == &S) {
            if (S.obj != NULL) {
                CALL_THIS(((uint32_t *)*S.obj)[0], S.obj, 1);
            }
        } else {
            VSRef *nx = S.next;
            VSRef *pv = S.prev;
            nx->prev = pv;
            pv->next = nx;
        }
    }
}
