#include "../decomp.h"

/* Handles code 0x1c: invokes a virtual method and records whether it returned zero */
typedef struct Obj_4a6920 Obj_4a6920;
struct Obj_4a6920 {
    uint32_t field0;   /* 0x00 */
    uint32_t *inner;   /* 0x04 */
    uint8_t flag;      /* 0x08 */
};
_Static_assert(offsetof(Obj_4a6920, inner) == 4 && offsetof(Obj_4a6920, flag) == 8, "Obj_4a6920");

GAME_FN(0x4a6920, THISCALL, uint32_t, DirectKeyboard_OnMessage, (Obj_4a6920 *self, uint32_t arg0, uint32_t code, uint32_t flagArg, uint32_t arg3)) {
    if (code == 0x1c && flagArg != 0 && self->flag == 0) {
        uint32_t *inner = self->inner;
        uint32_t result = CALL_STD(*(uint32_t *)(*inner + 0x1c), inner);
        self->flag = (result == 0);
    }
    return 0;
}
