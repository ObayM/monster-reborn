#include "../decomp.h"

/* Initializes the tutorial menu state and resets the active tutorial flag */
GAME_FN(0x48dd80, THISCALL, uint32_t, TutorialMenu_Init, (uint8_t *self)) {
    uint32_t obj = *(uint32_t *)(self + 0xc);
    CALL(KeyBindings_IgnoreUntilUpdate, (char *)(obj + 0x410));

    obj = *(uint32_t *)(self + 0xc);
    uint32_t vtbl = *(uint32_t *)(obj + 0x248);
    CALL_THIS(*(uint32_t *)(vtbl + 0x18), (void *)(obj + 0x248));

    CALL(ImageList_LoadGameFile, (uint32_t *)(self + 0x1c), (uint32_t)STR(0x5ec888, "tutorial/menu.txt"));
    uint32_t result = CALL(TutorialBustUp_SetSide, (void *)(self + 0x16c), 0);

    Game_FrameCount = 0;
    return result;
}
