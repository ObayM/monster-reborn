#include "../decomp.h"

/* resets a title-screen state object and loads title/title.txt */
GAME_FN(0x4885a0, THISCALL, uint32_t, IntroScreen_Init, (uint8_t *self)) {
    CALL(KeyBindings_IgnoreUntilUpdate, FIELD(uint8_t *, self, 0xc) + 0x410);
    uint8_t *p = FIELD(uint8_t *, self, 0xc);
    uint32_t vt = FIELD(uint32_t, p, 0x248);
    CALL_THIS(FIELD(uint32_t, vt, 0x18), p + 0x248);
    FIELD(uint32_t, self, 0x14) = 0xfffffffc;
    FIELD(uint32_t, self, 0x10) = 0;
    CALL(ImageList_LoadGameFile, self + 0x18, STR(0x5ec7d4, "title/title.txt"));
    return CALL(Audio_FadeOutMusic, 0x10);
}
