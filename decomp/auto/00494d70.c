#include "../decomp.h"

/* virtual dispatcher: picks a value based on two virtual predicates on this */
GAME_FN(0x494d70, THISCALL, uint32_t, MusicPlayer_GetPosition, (uint32_t *self)) {
    uint32_t *obj;
    if ((uint8_t)CALL_THIS(((uint32_t *)*self)[0x1c / 4], self)) {
        obj = (uint32_t *)self[2];
        return CALL_THIS(((uint32_t *)*obj)[0x24 / 4], obj);
    }
    if ((uint8_t)CALL_THIS(((uint32_t *)*self)[0x44 / 4], self)) {
        return self[0x38 / 4];
    }
    obj = (uint32_t *)self[2];
    return CALL_THIS(((uint32_t *)*obj)[0x40 / 4], obj);
}
