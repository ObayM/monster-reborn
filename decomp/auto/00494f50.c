#include "../types/music_player.h"

/* Fills in a new audio factory reference and links it into the player's factory ring. */
GAME_FN(0x494f50, THISCALL, SharedRef *, MusicPlayer_GetFactory, (MusicPlayer *self, SharedRef *ref)) {
    SharedRef *factory = &self->factory;

    ref->vtbl = ADDR(AudioFactoryRef_Vtable);
    SHARED_REF_JOIN(ref, factory)
    return ref;
}
