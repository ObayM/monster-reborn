#include "../types/game.h"
#include "../types/screen.h"

/* title screen state init: resets fields, loads title/option text resources, sets up sub-objects */
GAME_FN(0x488850, THISCALL, uint32_t, TitleScreen_Init, (TitleScreen *self)) {
    Game *game = (Game *)self->screen.game;
    CALL(KeyBindings_IgnoreUntilUpdate, game->keys);

    game = (Game *)self->screen.game;
    VCALL(&game->mouse, 0x18);

    self->state = 1;
    self->next_state = 0;
    self->time = -4;
    self->unknown_1c = 0;
    self->choice = -1;

    CALL(ImageList_LoadGameFile, &self->pictures, STR(0x5ec7d4, "title/title.txt"));
    CALL(ImageList_LoadGameFile, &self->options, STR(0x5ec7f0, "title/option.txt"));
    CALL(VolumeSlider_Init, &self->volume, &self->options);
    self->volume.value = Save_Volume >> 4;

    Game_FrameCount = 0;
    return CALL(Audio_FadeOutMusic, 0x10);
}
