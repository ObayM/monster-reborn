#include "../decomp.h"

typedef struct Obj417bd0 {
    uint8_t pad_00[0x14];   /* 0x00 */
    uint32_t vtable;        /* 0x14 */
    uint8_t pad_18[0x5c];   /* 0x18 */
    uint32_t vec_begin;     /* 0x74 */
    uint32_t vec_end;       /* 0x78 */
    uint32_t vec_cap;       /* 0x7c */
    uint8_t pad_80[0x14];   /* 0x80 */
    uint32_t refptr;        /* 0x94 */
    uint32_t field_98;      /* 0x98 */
    uint32_t field_9c;      /* 0x9c */
} Obj417bd0;
_Static_assert(offsetof(Obj417bd0, vtable) == 0x14, "vtable");
_Static_assert(offsetof(Obj417bd0, vec_begin) == 0x74, "vec_begin");
_Static_assert(offsetof(Obj417bd0, vec_end) == 0x78, "vec_end");
_Static_assert(offsetof(Obj417bd0, vec_cap) == 0x7c, "vec_cap");
_Static_assert(offsetof(Obj417bd0, refptr) == 0x94, "refptr");
_Static_assert(offsetof(Obj417bd0, field_98) == 0x98, "field_98");
_Static_assert(offsetof(Obj417bd0, field_9c) == 0x9c, "field_9c");

/* destroys the object's member at 0x14 and releases its referenced resource */
GAME_FN(0x417bd0, THISCALL, uint32_t, TrialPanel_Destruct, (Obj417bd0 *self))
{
    uint32_t esi = (uint32_t)self + 0x14;
    uint32_t p = self->refptr;
    if (p != 0) {
        uint32_t e = p - 1;
        uint8_t c = *(uint8_t *)e;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, e);
        } else {
            *(uint8_t *)e = (uint8_t)(c - 1);
        }
    }
    self->refptr = 0;
    self->field_98 = 0;
    self->field_9c = 0;
    self->vtable = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), esi, 0x7fffffff);

    uint32_t end = self->vec_end;
    uint32_t begin = self->vec_begin;
    uint32_t i = begin;
    if (i != end) {
        do {
            CALL(OwnedPtr_Delete, i, 0);
            i += 8;
        } while (i != end);
    }
    self->vec_end = begin;
    CALL(Mem_Free, self->vec_begin);
    self->vec_begin = 0;
    self->vec_end = 0;
    self->vec_cap = 0;
    CALL(AssetList_Destruct, esi);
    return CALL(ScreenObject_Destruct, self);
}
