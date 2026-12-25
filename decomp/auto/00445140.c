#include "../types/match.h"
#include "../types/screen_object.h"

/* constructor for a prize-card spark */
GAME_FN(0x445140, THISCALL, uint32_t, Spark_Construct, (Spark *self)) {
    ScreenObject *object = (ScreenObject *)self;

    CALL(ScreenObject_Construct, object, 1);
    object->vtbl = ADDR(Spark_Vtable);
    self->time = 0;
    object->active = 0;
    object->layer = 0x701;
    return (uint32_t)self;
}
