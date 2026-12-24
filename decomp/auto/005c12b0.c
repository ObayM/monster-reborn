#include "../decomp.h"

/* goes on with fading the music, stops it at the end and starts what's waiting */
GAME_FN(0x5c12b0, CDECLCALL, uint8_t, FadeMusic_5c12b0, (void))
{
    uint32_t *music = GAME_VAR(uint32_t *, 0xa538ac);
    if (music && !(uint8_t)CALL_THIS(FIELD(uint32_t, *music, 0x1c), music) && !GAME_VAR(uint32_t, 0xa538b4)) CALL_CDECL(0x5c19e0);
    else if (GAME_VAR(uint32_t, 0xa538bc) && !GAME_VAR(uint32_t, 0xa538b4)) { CALL_CDECL(0x5c1630, 0xa538bc); GAME_VAR(uint32_t, 0xa538bc) = 0; }
    if (!GAME_VAR(uint32_t, 0xa538b4)) return 1;
    music = GAME_VAR(uint32_t *, 0xa538ac);
    if (music) { int32_t volume = CALL_THIS(FIELD(uint32_t, *music, 0x38), music) + GAME_VAR(uint32_t, 0xa538b8); volume = volume < -10000 ? -10000 : volume > 0 ? 0 : volume; music = GAME_VAR(uint32_t *, 0xa538ac); CALL_THIS(FIELD(uint32_t, *music, 0x34), music, volume); }
    if (!--GAME_VAR(uint32_t, 0xa538b4)) CALL_CDECL(0x5c19e0);
    return 1;
}
