#include "../types/sound.h"

/* If the sound buffer is gone or lost, releases it and loads the sound again from its name */
GAME_FN(0x55e9b0, THISCALL, uint32_t, Sound_ReloadIfLost, (Sound *self)) {
    if (self->name.length != 0) {
        uint32_t buffer = self->buffer;
        if (buffer == 0) return 1;
        uint32_t status = 0;
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, buffer, 0), 0x24), buffer, (uint32_t)&status);
        if ((status & 2) == 0) return 0;
    }

    if (self->buffer != 0) {
        uint32_t buffer = self->buffer;
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, buffer, 0), 8), buffer);
        self->buffer = 0;
    }

    /* two strings as four words each, the second one is passed to Load by value */
    uint32_t name[4];
    uint32_t argument[4];
    uint8_t allocator = ORIG_STACK(uint8_t, 0xb);
    name[1] = 0;
    name[0] = allocator;
    name[2] = 0;
    name[3] = 0;
    CALL(String_AssignSub, name, (uint32_t)self + 8, 0, String_NoPosition);

    argument[0] = *(uint8_t *)name;
    argument[1] = 0;
    argument[2] = 0;
    argument[3] = 0;
    CALL(String_AssignSub, argument, name, 0, String_NoPosition);

    uint32_t result = VCALL(self, SOUND_LOAD, argument[0], argument[1], argument[2], argument[3]);
    if (name[1]) {
        uint8_t *users = (uint8_t *)name[1] - 1;
        if (*users != 0 && *users != 0xff)
            --*users;
        else
            CALL(Mem_Free, users);
    }
    return result;
}
