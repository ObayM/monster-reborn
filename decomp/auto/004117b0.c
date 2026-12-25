#include "../types/game.h"

GAME_FN(0x4117b0, THISCALL, uint32_t, Game_GetStage, (Game *self)) {
    return (uint32_t)&self->stage;
}
