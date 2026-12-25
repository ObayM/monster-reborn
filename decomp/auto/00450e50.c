#include "../types/card_view.h"
#include "../types/screen_object.h"

/* the break effect: the card picture that flies apart where a card is destroyed */
typedef struct BreakEffect {
    ScreenObject object;        /* 0x00 */
    int32_t count;              /* 0x10 */
    int32_t x;                  /* 0x14  where the effect is drawn */
    int32_t y;                  /* 0x18 */
    CardSpot spot;              /* 0x1c  the card that is breaking */
    Layout layout;              /* 0x20  the picture set of the effect */
    CardArt art;                /* 0xac  the card's own pictures */
} BreakEffect;
_Static_assert(offsetof(BreakEffect, layout) == 0x20, "BreakEffect.layout");
_Static_assert(offsetof(BreakEffect, art) == 0xac, "BreakEffect.art");

/* still busy while the count is under 64 */
GAME_FN(0x450e50, THISCALL, uint32_t, BreakEffect_IsBusy, (BreakEffect *effect))
{
    return effect->count < 64;
}
