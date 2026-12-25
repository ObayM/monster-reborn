#include "../types/sound.h"

/* Replaces the sound in slot idx with a fresh one, builds a string from the slot's entry name, and asks the
 * object in the matching shared ref to load it (the string goes by value) */
GAME_FN(0x5601d0, THISCALL, uint32_t, SoundList_Load, (SoundList *self, int32_t idx)) {
    SoundSlot *slot = (SoundSlot *)self->sounds.first + idx;
    uint8_t had_sound = slot->owns;
    slot->owns = 0;
    if (had_sound) {
        Sound *old_sound = slot->sound;
        slot->sound = NULL;
        if (old_sound) VCALL(old_sound, SOUND_DELETE, 1);
    } else {
        slot->sound = NULL;
    }

    uint32_t mem = CALL(Mem_Alloc, sizeof(Sound));
    Sound *new_sound = (Sound *)(mem ? CALL(Sound_Construct, (Sound *)mem) : 0);
    slot->sound = new_sound;
    slot->owns = 1;

    const char *name_text = self->list.entries[idx].name;
    uint32_t length = 0;
    while (name_text[length] != 0) length++;

    /* the string is passed by value, so its raw words are kept reachable */
    union { String name; uint32_t words[4]; } slot_name;
    slot_name.words[0] = 0;
    slot_name.name.alloc = (uint8_t)idx;
    slot_name.words[1] = 0;
    slot_name.words[2] = 0;
    slot_name.words[3] = 0;
    if ((uint8_t)CALL(String_Reserve, &slot_name.name, length, 1) != 0) {
        char *text = slot_name.name.text;
        for (uint32_t i = 0; i < length; i++) text[i] = name_text[i];
        CALL(String_SetLength, &slot_name.name, length);
    }

    SharedRef *ref = (SharedRef *)CALL(ImageList_GetSlot, &self->sounds, idx);
    void *object = (void *)CALL(SharedRef_GetObject, ref);
    return VCALL(object, SOUND_LOAD, slot_name.words[0], slot_name.words[1], slot_name.words[2], slot_name.words[3]);
}
