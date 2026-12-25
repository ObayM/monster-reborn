#include "../types/music_player.h"

/* forwards to the Music object's duration method */
GAME_FN(0x494e00, THISCALL, uint32_t, MusicPlayer_GetDuration, (MusicPlayer *player)) {
    void *music = (void *)(uintptr_t)FIELD(uint32_t, player, 0x8);
    uint32_t vtbl = FIELD(uint32_t, music, 0);
    uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x18);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, music);
}
