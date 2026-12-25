#include "../decomp.h"

/* sets a boolean flag byte */
GAME_FN(0x4182d0, CDECLCALL, void, CardView_EnableHoverGlow, (void)) {
    CardView_HoverGlow = 1;
}
