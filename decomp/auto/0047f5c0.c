#include "../decomp.h"

/* sets state 0x100 at +0x410, then runs a chain of init steps with the given argument */
GAME_FN(0x47f5c0, THISCALL, uint32_t, CardAlbum_FirstFrame, (uint32_t self, uint32_t arg)) {
    FIELD(uint32_t, self, 0x410) = 0x100;
    CALL(CardAlbum_PointAt, self, 0x33);
    CALL(ScreenObject_UpdateAll, 1);
    CALL(ScreenObject_DrawAll, arg, 1);
    CALL(CardAlbum_DrawPageArrows, self, arg);
    CALL(CardAlbum_DrawDecorations, self, arg);
    CALL(CardAlbum_DrawCards, self, arg);
    return CALL(CardAlbum_DrawCounter, self, arg);
}
