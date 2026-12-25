#include "../types/game.h"
#include "../types/tutorial.h"

/* loads the tutorial menu's pictures, silences input and puts the character on the left */
GAME_FN(0x48dd80, THISCALL, uint32_t, TutorialMenu_Init, (TutorialMenu *self)) {
    Game *game = (Game *)self->screen.game;
    CALL(KeyBindings_IgnoreUntilUpdate, game->keys);

    game = (Game *)self->screen.game;
    GameMouse *mouse = &game->mouse;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, mouse, 0), 0x18), mouse);

    CALL(ImageList_LoadGameFile, &self->pictures.list, STR(0x5ec888, "tutorial/menu.txt"));
    uint32_t result = CALL(TutorialBustUp_SetSide, &self->bust_up, 0);

    Game_FrameCount = 0;
    return result;
}
