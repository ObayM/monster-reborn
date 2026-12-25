#include "../types/std.h"

typedef struct Obj412 Obj412;

struct Obj412 {
    uint32_t pad_00;      /* 0x00 */
    SharedRef ref04;      /* 0x04 */
    uint32_t pad_14[2];   /* 0x14 */
    SharedRef ref1c;      /* 0x1c */
    uint32_t pad_2c;      /* 0x2c */
    uint8_t pad_30[0x2c]; /* 0x30 */
    uint32_t field_5c;    /* 0x5c */
};

_Static_assert(offsetof(Obj412, ref04) == 4 && offsetof(Obj412, ref1c) == 0x1c && offsetof(Obj412, field_5c) == 0x5c, "Obj412");

/* releases one holder of a shared object; the last holder destroys the owned object and its subobjects */
GAME_FN(0x412410, THISCALL, void, SharedRef_DestructSceneStack, (SharedRef *self))
{
    SharedRef *next = self->next;

    self->vtbl = ADDR(SceneStackRef_Vtable);
    if (next == NULL) {
        self->obj = NULL;
        self->vtbl = ADDR(BaseRef_Vtable);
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
            obj->ref1c.vtbl = ADDR(SceneRef_Vtable);
            CALL(SharedRef_ReleaseScene, &obj->ref1c);
            obj->ref1c.vtbl = ADDR(BaseRef_Vtable);

            next = (SharedRef *)obj->ref04.next;
            obj->ref04.vtbl = ADDR(SceneFactoryRef_Vtable);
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
            obj->ref04.vtbl = ADDR(BaseRef_Vtable);
            CALL(Mem_Free, obj);
        }
    }
    self->prev = NULL;
    self->next = NULL;
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}
