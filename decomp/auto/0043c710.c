#include "../decomp.h"

/* initializes two countdown/timer fields of the object */
typedef struct TimedObj TimedObj;
struct TimedObj {
    uint8_t pad[0x18];  /* 0x00 */
    uint32_t field18;   /* 0x18 */
    uint32_t field1c;   /* 0x1c */
};
_Static_assert(offsetof(TimedObj, field18) == 0x18 && offsetof(TimedObj, field1c) == 0x1c, "TimedObj");

GAME_FN(0x43c710, THISCALL, void, TimedObj_Init_43c710, (TimedObj *self)) {
    self->field18 = 9;
    self->field1c = 8;
}
