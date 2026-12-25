#include "../decomp.h"

/* destroys the one object a slot of an owned vector may hold */
typedef struct RefHolder RefHolder;
struct RefHolder {
    uint8_t flag; /* 0x00 */
    uint32_t *obj; /* 0x04 */
};
_Static_assert(offsetof(RefHolder, flag) == 0 && offsetof(RefHolder, obj) == 4, "RefHolder");

GAME_FN(0x417fa0, CDECLCALL, void, OwnVec_DestroyElement, (RefHolder *self)) {
    if (self->flag != 0 && self->obj != 0) {
        CALL_THIS(((uint32_t *)*self->obj)[0], self->obj, 1);
    }
}
