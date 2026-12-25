#include "../types/music.h"

/* waits for the worker: clears the prepared flag, creates an event, starts the reader thread, waits on the event, then closes it */
GAME_FN(0x490b20, THISCALL, uint32_t, Music_Play, (uint8_t *self)) {
    Music *music = (Music *)(self - 0x6c);
    if (music->opened == 0) {
        return 0;
    }
    CALL(Music_OpenReader, music);
    music->prepared = 0;
    music->event = WIN32(CreateEventA, 0, 0, 0, 0);
    VCALL(music, 0x04);
    WIN32(WaitForSingleObject, music->event, 0xffffffff);
    WIN32(CloseHandle, music->event);
    music->event = 0;
    return 1;
}
