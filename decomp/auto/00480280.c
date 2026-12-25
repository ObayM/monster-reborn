#include "../decomp.h"

typedef struct Obj_480280 Obj_480280;
struct Obj_480280 {
    uint8_t pad_00[0x18];
    uint32_t f18; /* 0x18 */
    uint32_t f1c; /* 0x1c */
    uint32_t f20; /* 0x20 */
    uint32_t f24; /* 0x24 */
};

typedef struct Owner_480280 Owner_480280;
struct Owner_480280 {
    uint8_t pad_00[4];
    Obj_480280 *obj; /* 0x04 */
};

_Static_assert(offsetof(Obj_480280, f18) == 0x18 &&
               offsetof(Obj_480280, f1c) == 0x1c &&
               offsetof(Obj_480280, f20) == 0x20 &&
               offsetof(Obj_480280, f24) == 0x24,
               "Obj_480280");
_Static_assert(offsetof(Owner_480280, obj) == 4, "Owner_480280");

/* computes a span descriptor and passes it to the target object's virtual method */
GAME_FN(0x480280, THISCALL, uint32_t, NumberFont_DrawDigit,
        (uint8_t *self, uint32_t *arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5))
{
    Obj_480280 *pre = ((Owner_480280 *)self)->obj;
    uint32_t local[4];

    local[0] = pre->f18;
    local[1] = pre->f1c;
    local[2] = pre->f20;
    local[3] = pre->f24;

    uint32_t r = CALL(NumberFont_GetDigitWidth, self);
    uint32_t used = arg5 ? arg5 : r;
    uint32_t remaining = arg2 - used;

    uint32_t first = r * arg4;
    local[0] = first;
    uint32_t second = first + r;
    local[2] = second;

    Obj_480280 *obj = ((Owner_480280 *)self)->obj;
    uint32_t *vtbl = *(uint32_t **)arg1;
    uint32_t fn = vtbl[2];
    CALL_THIS(fn, arg1, obj, remaining, arg3, local, 0, 0);

    return remaining;
}
