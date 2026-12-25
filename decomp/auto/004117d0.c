#include "../types/game.h"

GAME_FN(0x4117d0, THISCALL, uint32_t, Game_GetDeckStore, (Game *self)) {
    return (uint32_t)&self->deck_store;
}
