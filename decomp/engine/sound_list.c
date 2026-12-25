/* The sounds of the game by number, loaded when first used */
#include "../types/sound.h"

/* constructor: calls the base ctor, stores the top byte of `this` in the vector's allocator byte
 * (a quirk of the original), zeroes the vector, sets the vtable */
GAME_FN(0x55ff10, THISCALL, uint32_t, SoundList_Construct, (SoundList *self)) {
    CALL(AssetList_Construct, &self->list);
    self->sounds.alloc = (uint8_t)((uint32_t)self >> 24);
    self->sounds.first = NULL;
    self->sounds.last = NULL;
    self->sounds.end = NULL;
    self->list.vtbl = ADDR(SoundList_Vtable);
    return (uint32_t)self;
}

GAME_DELETE(0x55ff40, SoundList_Delete, SoundList_Destruct)

/* destructor: tears down a vector of 8-byte {flag, owned object} entries, then the base part */
GAME_FN(0x55ff60, THISCALL, uint32_t, SoundList_Destruct, (uint32_t *self)) {
    char *end;
    char *slot;
    self[0] = ADDR(SoundList_Vtable);
    CALL(SoundList_Clear, self);
    end = (char *)self[0x19];
    slot = (char *)self[0x18];
    for (; slot != end; slot += 8) {
        if (*slot != 0) {
            uint32_t *sound = *(uint32_t **)(slot + 4);
            if (sound != 0) {
                CALL_THIS(((uint32_t *)*sound)[0], sound, 1);
            }
        }
    }
    CALL(Mem_Free, self[0x18]);
    self[0x18] = 0;
    self[0x19] = 0;
    self[0x1a] = 0;
    return CALL(AssetList_Destruct, self);
}

/* Makes room for as many sounds as there are names. */
GAME_FN(0x560000, THISCALL, void, SoundList_Resize, (SoundList *self)) {
    uint8_t *tmp = (uint8_t *)guest_frame() + 0x08;
    tmp[0] = 0;
    FIELD(uint32_t, tmp, 4) = 0;
    SoundSlot *empty = (SoundSlot *)tmp;

    uint32_t count = self->list.count;
    SoundSlot *first = (SoundSlot *)self->sounds.first;
    uint32_t have = 0;
    if (first != NULL) have = (uint32_t)((SoundSlot *)self->sounds.last - first);

    if (have < count) {
        CALL(Vector_InsertOwnedPtr, &self->sounds, self->sounds.last, count - have, empty);
    } else if (first != NULL) {
        SoundSlot *last = (SoundSlot *)self->sounds.last;
        if (count < (uint32_t)(last - first)) {
            SoundSlot *new_last = first + count;
            for (SoundSlot *slot = new_last; slot != last; slot++) {
                if (slot->owns != 0 && slot->sound != NULL) VCALL(slot->sound, SOUND_DELETE, 1);
            }
            self->sounds.last = (uint8_t *)new_last;
        }
    }

    if (empty->owns != 0 && empty->sound != NULL) VCALL(empty->sound, SOUND_DELETE, 1);
}

/* Stops everything and deletes the sounds. */
GAME_FN(0x560100, THISCALL, void, SoundList_Clear, (SoundList *self)) {
    uint32_t *vtbl = (uint32_t *)self->list.vtbl;
    CALL_THIS(vtbl[5], self, 0x7fffffff);

    char *begin = (char *)FIELD(uint32_t, self, 0x60);
    char *end = (char *)FIELD(uint32_t, self, 0x64);
    for (char *entry = begin; entry != end; entry += 8) {
        if (*(uint8_t *)entry != 0) {
            Sound *sound = (Sound *)FIELD(uint32_t, entry, 4);
            if (sound != NULL) {
                uint32_t *sound_vtbl = (uint32_t *)sound->vtbl;
                CALL_THIS(sound_vtbl[0], sound, 1);
            }
        }
    }
    FIELD(uint32_t, self, 0x64) = (uint32_t)begin;
}

/* The sound with this number, 0 if it can't be loaded. */
GAME_FN(0x560190, THISCALL, uint32_t, SoundList_Get, (SoundList *self, uint32_t index)) {
    if (VCALL(self, ASSETLIST_USE, index, 0xffffffff) != 0) {
        return 0;
    }
    ((int32_t *)self->list.age.data)[index] = 0;
    return (uint32_t)((SoundSlot *)self->sounds.first)[index].sound;
}

/* Puts a new sound in the slot and loads it from the file named by the list's entry. */
GAME_FN(0x5601d0, THISCALL, uint32_t, SoundList_Load, (SoundList *self, int32_t index))
{
    SoundSlot *slot = (SoundSlot *)self->sounds.first + index;
    uint8_t had_sound = slot->owns;
    slot->owns = 0;
    if (had_sound) {
        Sound *old_sound = slot->sound;
        slot->sound = NULL;
        if (old_sound) {
            VCALL(old_sound, SOUND_DELETE, 1);
        }
    } else {
        slot->sound = NULL;
    }

    uint32_t memory = CALL(Mem_Alloc, sizeof(Sound));
    Sound *new_sound = (Sound *)(memory ? CALL(Sound_Construct, (Sound *)memory) : 0);
    slot->sound = new_sound;
    slot->owns = 1;

    const char *name_text = self->list.entries[index].name;
    uint32_t length = 0;
    while (name_text[length] != 0) {
        length++;
    }

    /* the string is passed by value, so its raw words are kept reachable */
    union { String name; uint32_t words[4]; } slot_name;
    slot_name.words[0] = 0;
    slot_name.name.alloc = (uint8_t)index;
    slot_name.words[1] = 0;
    slot_name.words[2] = 0;
    slot_name.words[3] = 0;
    if ((uint8_t)CALL(String_Reserve, &slot_name.name, length, 1) != 0) {
        char *text = slot_name.name.text;
        for (uint32_t i = 0; i < length; i++) {
            text[i] = name_text[i];
        }
        CALL(String_SetLength, &slot_name.name, length);
    }

    SharedRef *ref = (SharedRef *)CALL(ImageList_GetSlot, &self->sounds, index);
    void *object = (void *)CALL(SharedRef_GetObject, ref);
    return VCALL(object, SOUND_LOAD, slot_name.words[0], slot_name.words[1], slot_name.words[2], slot_name.words[3]);
}

/* clears an 8-byte slot in the sound array and destroys the sound it referenced */
GAME_FN(0x5602f0, THISCALL, uint32_t, SoundList_Unload, (SoundList *self, uint32_t index)) {
    SoundSlot *slot = &((SoundSlot *)self->sounds.first)[index];
    uint8_t active = slot->owns;

    slot->owns = 0;
    if (active == 0) {
        slot->sound = NULL;
        return 0;
    }

    Sound *sound = slot->sound;
    slot->sound = NULL;
    if (sound != NULL) {
        VCALL(sound, SOUND_DELETE, 1);
    }
    return 0;
}

GAME_EMPTY_INIT(0x560330, SoundList_StaticInit)

/* computes base + index * 0x24, where base is the pointer stored at this+8 */
GAME_FN(0x560360, THISCALL, uint32_t, Array_GetElem, (uint32_t this_ptr, uint32_t index)) {
    return FIELD(uint32_t, this_ptr, 0x8) + index * 0x24;
}

GAME_EMPTY_INIT(0x560370, SoundList_StaticInit2)
GAME_EMPTY_INIT(0x5603a0, SoundList_StaticInit3)
GAME_EMPTY_INIT(0x5603d0, SoundList_StaticInit4)
GAME_EMPTY_INIT(0x560400, SoundList_StaticInit5)
