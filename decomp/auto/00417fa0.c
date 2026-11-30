#include "../decomp.h"

/* if the flag is set and an object is held, call its virtual function at vtable[0] with argument 1 */
typedef struct RefHolder RefHolder;
struct RefHolder {
    uint8_t flag; /* 0x00 */
    uint32_t *obj; /* 0x04 */
};
_Static_assert(offsetof(RefHolder, flag) == 0 && offsetof(RefHolder, obj) == 4, "RefHolder");

GAME_FN(0x417fa0, CDECLCALL, void, RefHolder_ReleaseVirtual_417fa0, (RefHolder *self)) {
    if (self->flag != 0) {
        uint32_t *obj = self->obj;
        if (obj != 0) {
            CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
        }
    }
}
