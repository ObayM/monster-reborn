#include "../types/screen.h"

/* once the video is over, tells the scene stack to move on */
GAME_FN(0x488830, THISCALL, uint32_t, MovieScreen_Update, (MovieScreen *self, uint32_t unused)) {
    uint32_t playing = VCALL(&self->movie, MOVIE_IS_PLAYING);
    if ((uint8_t)playing != 0) return playing;
    void *scenes = (void *)self->screen.scenes;
    return VCALL(scenes, 0, 2);
}
