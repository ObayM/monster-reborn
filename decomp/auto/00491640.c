#include "../types/audio_reader.h"

/* Lets go of a reader through its virtual destructor. */
GAME_FN(0x491640, THISCALL, void, AudioReader_Release, (void *self))
{
    if (self) VCALL(self, READER_DELETE, 1);
}
