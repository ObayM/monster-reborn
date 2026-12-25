#include "../types/screen_object.h"

/* a click animation shown at one spot on the duelling field (vtable ClickEffect_Vtable) */
typedef struct ClickEffect {
    ScreenObject object;    /* 0x00 */
    uint32_t unknown_10;    /* 0x10 */
    uint32_t x;             /* 0x14 */
    uint32_t y;             /* 0x18 */
} ClickEffect;

/* constructor: calls base init with 4, then sets vtable and fields */
GAME_FN(0x451f70, THISCALL, uint32_t *, ClickEffect_Construct, (ClickEffect *self, uint32_t x, uint32_t y)) {
    CALL(ScreenObject_Construct, &self->object, 4);
    self->x = x;
    self->unknown_10 = 0;
    self->object.vtbl = ADDR(ClickEffect_Vtable);
    self->y = y;
    self->object.layer = 0xf00;
    return (uint32_t *)self;
}
