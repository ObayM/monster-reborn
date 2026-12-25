#include "../types/deck_card_info.h"

/* Editing or side deck change, loads the matching layout. */
GAME_FN(0x46f1d0, THISCALL, void, DeckCardInfo_SetMode, (DeckCardInfo *self, int32_t mode)) {
    self->mode = mode;
    const char *name;
    if (mode == 1) {
        name = (const char *)STR(0x5ec478, "deck_c/kaban_swap.txt");
    } else {
        name = (const char *)STR(0x5ec490, "deck_c/kaban_detail.txt");
    }
    CALL(ImageList_LoadGameFile, &self->pictures, name);
    Game_FrameCount = 0;
    self->info.name_color = 0x7e3510;
    self->info.type_color = 0x7e;
    self->info.text_color = 0x101010;
    self->info.stats_color = 0x101010;
}
