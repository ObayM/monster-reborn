#include "../types/screen.h"

/* resets a title-screen state object and loads title/title.txt */
GAME_FN(0x4885a0, THISCALL, uint32_t, IntroScreen_Init, (IntroScreen *self)) {
    CALL(KeyBindings_IgnoreUntilUpdate, (uint8_t *)self->screen.game + 0x410);
    uint8_t *obj = (uint8_t *)self->screen.game + 0x248;
    VCALL(obj, 0x18);
    self->time = -4;
    self->step = 0;
    CALL(ImageList_LoadGameFile, &self->pictures, STR(0x5ec7d4, "title/title.txt"));
    return CALL(Audio_FadeOutMusic, 0x10);
}
