#include "../decomp.h"

typedef struct Ref412 Ref412;
typedef struct Obj412 Obj412;

struct Ref412 {
    uint32_t vtbl;   /* 0x00 */
    void *obj;       /* 0x04 */
    Ref412 *next;    /* 0x08 */
    Ref412 *prev;    /* 0x0c */
};

struct Obj412 {
    uint32_t pad_00;      /* 0x00 */
    Ref412 ref04;         /* 0x04 */
    uint32_t pad_14[2];   /* 0x14 */
    Ref412 ref1c;         /* 0x1c */
    uint32_t pad_2c;      /* 0x2c */
    uint8_t pad_30[0x2c]; /* 0x30 */
    uint32_t field_5c;    /* 0x5c */
};

_Static_assert(offsetof(Ref412, obj) == 4 && offsetof(Ref412, next) == 8 && offsetof(Ref412, prev) == 0xc, "Ref412");
_Static_assert(offsetof(Obj412, ref04) == 4 && offsetof(Obj412, ref1c) == 0x1c && offsetof(Obj412, field_5c) == 0x5c, "Obj412");

/* releases one holder of a shared object; the last holder destroys the owned object and its subobjects */
GAME_FN(0x412410, THISCALL, void, SharedRef_DestructSceneStack, (Ref412 *self))
{
    Ref412 *next;

    self->vtbl = STR(0x5da680, "`'A");
    next = self->next;
    if (next == NULL) {
        self->obj = NULL;
        self->vtbl = ADDR(SharedRef_BaseVtable);
        return;
    }
    if (next != self) {
        next->prev = self->prev;
        self->prev->next = self->next;
    } else {
        Obj412 *obj = (Obj412 *)self->obj;
        if (obj != NULL) {
            while (obj->field_5c != 0) {
                CALL(Deque_PopFront, &obj->pad_30[0]);
            }
            obj->ref1c.vtbl = STR(0x5da678, "@'A");
            CALL(SharedRef_ReleaseScene, &obj->ref1c);
            obj->ref1c.vtbl = ADDR(SharedRef_BaseVtable);

            next = (Ref412 *)obj->ref04.next;
            obj->ref04.vtbl = STR(0x5da670, " 'A");
            if (next != NULL) {
                if (next == &obj->ref04) {
                    CALL(Mem_Free, obj->ref04.obj);
                } else {
                    next->prev = obj->ref04.prev;
                    obj->ref04.prev->next = obj->ref04.next;
                }
                obj->ref04.prev = NULL;
                obj->ref04.next = NULL;
            }
            obj->ref04.obj = NULL;
            obj->ref04.vtbl = ADDR(SharedRef_BaseVtable);
            CALL(Mem_Free, obj);
        }
    }
    self->prev = NULL;
    self->next = NULL;
    self->obj = NULL;
    self->vtbl = ADDR(SharedRef_BaseVtable);
}
