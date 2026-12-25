#include "../decomp.h"

/* title screen state init: resets fields, loads title/option text resources, sets up sub-objects */
GAME_FN(0x488850, THISCALL, uint32_t, TitleScreen_Init, (char *self)) {
    char *owner;
    uint32_t *obj;
    owner = FIELD(char *, self, 0xc);
    CALL(KeyBindings_IgnoreUntilUpdate, owner + 0x410);
    owner = FIELD(char *, self, 0xc);
    obj = (uint32_t *)(owner + 0x248);
    CALL_THIS(((uint32_t *)*obj)[6], obj);
    FIELD(uint32_t, self, 0x10) = 1;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x18) = 0xfffffffc;
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x20) = 0xffffffff;
    CALL(ImageList_LoadGameFile, self + 0x24, STR(0x5ec7d4, "title/title.txt"));
    CALL(ImageList_LoadGameFile, self + 0xb0, STR(0x5ec7f0, "title/option.txt"));
    CALL(VolumeSlider_Init, self + 0x13c, (uint32_t)(self + 0xb0));
    FIELD(uint32_t, self, 0x190) = (uint32_t)Save_Volume >> 4;
    Game_FrameCount = 0;
    return CALL(Audio_FadeOutMusic, 0x10);
}
