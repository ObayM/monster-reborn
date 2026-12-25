#include "../types/game.h"

GAME_FN(0x4117c0, THISCALL, uint32_t, Game_GetRegistry, (Game *self)) {
    return (uint32_t)&self->registry;
}
