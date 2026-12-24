#include "../decomp.h"

/* if flagged active and holding an object, call its virtual disposing method (vtable+0x2c) with 1 */
typedef struct HoldObj HoldObj;
struct HoldObj {
    uint8_t active;   /* 0x00 */
    uint8_t pad[3];   /* 0x01 */
    void *obj;        /* 0x04 */
};
_Static_assert(offsetof(HoldObj, obj) == 4, "HoldObj");

GAME_FN(0x495170, THISCALL, void, HoldObj_Dispose_495170, (HoldObj *self)) {
    if (self->active != 0 && self->obj != NULL) {
        void *obj = self->obj;
        uint32_t *vtbl = *(uint32_t **)obj;
        CALL_THIS(vtbl[0x2c / 4], obj, 1);
    }
}
