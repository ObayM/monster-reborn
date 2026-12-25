#include "../decomp.h"

/* destructor: resets vtable, decrements global refcount, deletes shared singleton when it reaches zero */
GAME_FN(0x413e90, THISCALL, void, NumberFont_Destruct, (uint32_t *self)) {
    *self = ADDR(NumberFont_Vtable);
    GAME_VAR(int32_t, ADDR(NumberFont_Users)) = GAME_VAR(int32_t, ADDR(NumberFont_Users)) - 1;
    if (GAME_VAR(int32_t, ADDR(NumberFont_Users)) == 0) {
        uint32_t *obj = GAME_VAR(uint32_t *, ADDR(NumberFont_Pictures));
        if (obj != NULL) {
            CALL_THIS(((uint32_t *)*obj)[0x34 / 4], obj, 1);
            GAME_VAR(uint32_t *, ADDR(NumberFont_Pictures)) = NULL;
        }
    }
}
