/* Screen that plays a movie */
#include "../types/game.h"
#include "../types/screen.h"

/* opens the test video, sizes it to the screen and turns on stretching and centering */
GAME_FN(0x4887b0, THISCALL, uint32_t, MovieScreen_Init, (MovieScreen *self)) {
    Game *game = (Game *)self->screen.game;
    CALL(KeyBindings_IgnoreUntilUpdate, game->keys);

    game = (Game *)self->screen.game;
    VCALL(&game->mouse, 0x18);

    CALL(Audio_FadeOutMusic, 0);

    MovieRef *movie = &self->movie;
    VCALL(movie, 4, STR(0x5ec7e4, "test.avi"));
    VCALL(movie, 0x54, 800, 600, 1);
    VCALL(movie, 0x44, 0, 0);

    uint8_t *flag = (uint8_t *)VCALL(movie, 0x58);
    *flag = 1;
    flag = (uint8_t *)VCALL(movie, 0x5c);
    *flag = 1;

    return VCALL(movie, 0xc);
}

/* once the video is over, tells the scene stack to move on */
GAME_FN(0x488830, THISCALL, uint32_t, MovieScreen_Update, (MovieScreen *self, uint32_t unused)) {
    uint32_t playing = VCALL(&self->movie, MOVIE_IS_PLAYING);
    if ((uint8_t)playing != 0) return playing;
    void *scenes = (void *)self->screen.scenes;
    return VCALL(scenes, 0, 2);
}
