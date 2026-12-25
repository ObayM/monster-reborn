#include "../decomp.h"

/* reads a byte field at offset 0x195 of the object */
GAME_FN(0x54bea0, THISCALL, uint8_t, Movie_HasAudio, (uint8_t *self)) {
    return self[0x195];
}
