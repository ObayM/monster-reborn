#include "../types/canvas.h"

GAME_FN(0x497810, THISCALL, uint32_t, Canvas_GetPixels, (Canvas *canvas)) {
    return (uint32_t)canvas->pixels;
}
