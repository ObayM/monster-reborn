#include "../decomp.h"

/* Editing or side deck change, loads the matching layout. */
GAME_FN(0x46f1d0, THISCALL, void, DeckCardInfo_SetMode, (uint8_t *self, int32_t mode)) {
    FIELD(int32_t, self, 0x1e0) = mode;
    const char *name;
    if (mode - 1 == 0) {
        name = (const char *)STR(0x5ec478, "deck_c/kaban_swap.txt");
    } else {
        name = (const char *)STR(0x5ec490, "deck_c/kaban_detail.txt");
    }
    CALL(ImageList_LoadGameFile, self + 0x1f0, name);
    Game_FrameCount = 0;
    FIELD(uint32_t, self, 0x1cc) = 0x7e3510;
    FIELD(uint32_t, self, 0x1d0) = 0x7e;
    FIELD(uint32_t, self, 0x1d4) = 0x101010;
    FIELD(uint32_t, self, 0x1d8) = 0x101010;
}
