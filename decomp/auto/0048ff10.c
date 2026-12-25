#include "../types/music.h"

/* destructor: releases the DirectSound buffer, drops one DirectSound user and resets the vtable */
GAME_FN(0x48ff10, THISCALL, void, StreamBuffer_Destruct, (StreamBuffer *self)) {
    self->vtbl = ADDR(StreamBuffer_Vtable);
    if (self->buffer != 0) {
        uint32_t buffer = self->buffer;
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, buffer, 0), 0x48), buffer);
        buffer = self->buffer;
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, buffer, 0), 0x08), buffer);
        self->buffer = 0;
    }
    DirectSound_Users = DirectSound_Users - 1;
    if (DirectSound_Users == 0) {
        uint8_t owned = DirectSound_Owned;
        DirectSound_Owned = 0;
        if (owned != 0) {
            uint32_t object = DirectSound_Object;
            DirectSound_Object = 0;
            if (object != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, object, 0), 4), object, 1);
            }
        } else {
            DirectSound_Object = 0;
        }
    }
    self->vtbl = ADDR(StreamBuffer_BaseVtable);
}
