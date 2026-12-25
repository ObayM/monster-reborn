#include "../types/audio.h"

/* Resets an effect's cooldown and fade counters */
GAME_FN(0x5c0ee0, CDECLCALL, uint8_t, Sfx_ClearTimers, (void **ptr)) {
    SfxEntry *entry = (SfxEntry *)*ptr;
    if (!entry) {
        return 0;
    }
    entry->cooldown = 0;
    entry->fade_frames = 0;
    entry->fade_step = 0;
    return 1;
}
