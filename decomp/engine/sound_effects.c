/* Table of effects: load, play, fade */
#include "../types/audio.h"
#include "../types/game_file.h"

/* fills count dwords at dst with value, returns pointer past the end */
GAME_FN(0x5c0540, CDECLCALL, uint32_t *, Mem_Fill32, (uint32_t *dst, uint32_t value, int32_t count)) {
    uint32_t n = (uint32_t)count;
    uint32_t *p = dst;
    if (n == 0) {
        return dst;
    }
    while (n != 0) {
        *p++ = value;
        n--;
    }
    return dst + count;
}

GAME_EMPTY_INIT(0x5c0570, Sfx_StaticInit2)

/* one-time init: clears state block, stores the folder and loads all sounds; 1 on success, 0 otherwise */
GAME_FN(0x5c05a0, CDECLCALL, uint8_t, Sfx_Init, (uint32_t param)) {
    if (Sfx_IsReady) {
        return 0;
    }
    CALL(Mem_Fill32, ADDR(Sfx_Count), 0, 6);
    if (param == 0) {
        CALL(Sfx_Shutdown);
        return 0;
    }
    Sfx_Folder = param;
    if ((uint8_t)CALL(Sfx_LoadAll) == 0) {
        CALL(Sfx_Shutdown);
        return 0;
    }
    Sfx_Volume = 127;
    Sfx_IsReady = 1;
    return 1;
}

/* releases every loaded sound and marks the module not ready */
GAME_FN(0x5c0600, CDECLCALL, unsigned char, Sfx_Shutdown, (void)) {
    CALL(Sfx_FreeAll);
    Sfx_IsReady = 0;
    return 1;
}

/* goes on with fading each sound and takes out the ones that are done.
   The entry layout (SfxEntry): 1 sound, 3 cooldown, 4 fade frames left, 5 fade step */
GAME_FN(0x5c0610, CDECLCALL, uint8_t, Sfx_UpdateFades, (void)) {
    for (int32_t i = 0; i < (int32_t)CALL(Sfx_GetCount); i++) {
        uint32_t *entry = (uint32_t *)(Sfx_Entries + i * 0x18);
        if (entry[3]) entry[3]--;
        if (!entry[4]) continue;
        uint32_t *sound = (uint32_t *)entry[1];
        int32_t volume = CALL_THIS(FIELD(uint32_t, *sound, 0x38), sound) + entry[5];
        volume = volume < -10000 ? -10000 : volume > 0 ? 0 : volume;
        sound = (uint32_t *)entry[1];
        CALL_THIS(FIELD(uint32_t, *sound, 0x34), sound, volume);
        if (!--entry[4]) CALL(Sfx_StopEntry, &entry);
    }
    return 1;
}

/* sets each entry's volume to the player volume scaled by its table row; stops at the first failure */
GAME_FN(0x5c06a0, CDECLCALL, uint32_t, Sfx_SetVolume, (int32_t *param)) {
    Sfx_Volume = *param;
    uint32_t count = CALL(Sfx_GetCount);
    if ((int32_t)count > 0) {
        int32_t i = 0;
        for (;;) {
            int32_t volume = Sfx_Volume;
            SfxEntry *entry = (SfxEntry *)Sfx_Entries + i;
            Sound *sound = entry->sound;
            uint32_t set_volume_fn = FIELD(uint32_t, sound->vtbl, 0x34);
            int32_t scaled = (int32_t)((uint32_t)volume * GAME_VAR(uint32_t, ADDR(Sfx_TableVolumes) + i * 0x10)) / 127;
            int32_t decibels = (int32_t)CALL(Audio_VolumeToDecibels, &scaled);
            uint32_t result = CALL_THIS(set_volume_fn, sound, decibels);
            if (result != 0) {
                return result & 0xffffff00u;
            }
            i++;
            count = CALL(Sfx_GetCount);
            if (i >= (int32_t)count) {
                break;
            }
        }
    }
    return (count & 0xffffff00u) | 1;
}

/* picks the entry of an effect handle, fades out or stops it, and starts the sound at the table's volume */
GAME_FN(0x5c0730, CDECLCALL, uint32_t, Sfx_Play, (uint32_t handle)) {
    uint32_t slot = handle;     /* the handle, then an entry or a volume where a call needs its address */
    int32_t index = (int32_t)CALL(Sfx_GetIndex, slot);
    SfxEntry *best = NULL;
    if (index < 0)
        return 0;
    SfxEntry *entry = (SfxEntry *)(Sfx_Entries + (uint32_t)index * sizeof(SfxEntry));

    /* there is only one copy of every effect */
    SfxEntry *copy = entry;
    for (int32_t i = 0; i < 1; i++, copy++) {
        if (copy->cooldown != 0)
            return 0;
    }

    uint8_t found_free = 0;
    copy = entry;
    for (int32_t i = 0; i < 1; i++, copy++) {
        Sound *sound = copy->sound;
        if ((uint8_t)VCALL(sound, SOUND_IS_PLAYING) == 0) {
            best = copy;
            found_free = 1;
            break;
        }
        uint32_t fade = copy->fade_frames;
        if (fade == 0 || fade > 5) {
            if (best != NULL) {
                int32_t position = (int32_t)CALL(Sound_GetPlayPosition, copy->sound);
                if (position == -1)
                    return 0;
                int32_t best_position = (int32_t)CALL(Sound_GetPlayPosition, best->sound);
                if (position >= best_position)
                    continue;
            }
            best = copy;
        }
    }

    if (found_free != 0) {
        slot = (uint32_t)entry;
        CALL(Sfx_FadeOutEntry, &slot, ADDR(Sfx_CutFadeFrames));
    } else {
        slot = (uint32_t)entry;
        CALL(Sfx_StopEntry, &slot);
    }

    Sound *sound = best->sound;
    if (sound == NULL)
        return 0;
    if (best->cooldown != 0)
        return 0;
    best->cooldown = 5;
    best->fade_frames = 0;

    uint32_t *methods = FIELD(uint32_t *, sound, 0);
    slot = (uint32_t)(((int32_t)Sfx_Volume * GAME_VAR(int32_t, ADDR(Sfx_TableVolumes) + (uint32_t)index * 16)) / 0x7f);
    uint32_t decibels = CALL(Audio_VolumeToDecibels, &slot);
    if (CALL_THIS(methods[SOUND_SET_VOLUME / 4], sound, decibels) != 0)
        return 0;
    if (VCALL(sound, SOUND_PLAY_FROM_START) != 0)
        return 0;

    methods = FIELD(uint32_t *, sound, 0);
    slot = (uint32_t)(((int32_t)Sfx_Volume * GAME_VAR(int32_t, ADDR(Sfx_TableVolumes) + (uint32_t)index * 16)) / 0x7f);
    decibels = CALL(Audio_VolumeToDecibels, &slot);
    return CALL_THIS(methods[SOUND_SET_VOLUME / 4], sound, decibels) != 0 ? 0 : (uint32_t)best;
}

/* checks that the object is set up, then runs two validation/step calls on it */
GAME_FN(0x5c08d0, CDECLCALL, uint32_t, Sfx_FadeOutEntry, (uint32_t *param_1, uint32_t param_2)) {
    if (*param_1 == 0) {
        return 0;
    }
    if ((CALL(Sfx_IsEntryValid, param_1) & 0xff) == 0) {
        return 0;
    }
    return (CALL(Sfx_StartFade, param_1, param_2) & 0xff) != 0;
}

/* Checks all active entries of a global list against a key via callback Sfx_StartFade */
GAME_FN(0x5c0910, CDECLCALL, uint32_t, Sfx_FadeOutEffectGroup, (int32_t *arg)) {
    uint32_t count = CALL(Sfx_GetCount);
    if ((int32_t)count <= 0) {
        return (count & 0xffffff00u) | 1u;
    }

    uint32_t idx = 0;
    uint32_t off = 0;
    do {
        uint32_t elem = Sfx_Entries + off;
        uint32_t obj = *(uint32_t *)(elem + 4);
        uint32_t *vtable = *(uint32_t **)obj;

        uint32_t vret = CALL_THIS(vtable[7], (void *)obj);
        if ((vret & 0xffu) != 0 && *(uint32_t *)(elem + 8) == 1) {
            int32_t local;
            local = (int32_t)elem;
            uint32_t r = CALL(Sfx_StartFade, &local, arg);
            if ((r & 0xffu) == 0) {
                return r & 0xffffff00u;
            }
        }

        idx++;
        off += 0x18;
        count = CALL(Sfx_GetCount);
    } while ((int32_t)idx < (int32_t)count);

    return (count & 0xffffff00u) | 1u;
}

/* checks every active entry of type 2 in the global 0x18-byte entry table; returns 0 as soon as the check at Sfx_StartFade fails */
GAME_FN(0x5c0980, CDECLCALL, uint32_t, Sfx_FadeOutMusicGroup, (uint32_t arg)) {
    int32_t i = 0;
    uint32_t off = 0;
    uint32_t cnt = CALL(Sfx_GetCount);
    uint32_t r;
    if ((int32_t)cnt <= 0)
        return cnt & ~0xffu | 1;
    for (;;) {
        uint8_t *base = GAME_VAR(uint8_t *, ADDR(Sfx_Entries));
        uint8_t *ent = base + off;
        uint32_t *obj = *(uint32_t **)(ent + 4);
        uint32_t *vt = (uint32_t *)obj[0];
        uint32_t al = CALL_THIS(vt[0x1c / 4], obj) & 0xff;
        if (al != 0 && *(int32_t *)(ent + 8) == 2) {
            uint32_t slot = (uint32_t)ent;
            r = CALL(Sfx_StartFade, &slot, arg);
            if ((r & 0xff) == 0)
                return r & ~0xffu;
        }
        i++;
        off += 0x18;
        cnt = CALL(Sfx_GetCount);
        if (!(i < (int32_t)cnt))
            break;
    }
    return cnt & ~0xffu | 1;
}

/* the number of effects in the table */
GAME_FN(0x5c09f0, CDECLCALL, uint32_t, Sfx_GetCount, (void)) {
    return Sfx_Count;
}

/* the duration of an effect in milliseconds, or 0 for a bad handle */
GAME_FN(0x5c0a00, CDECLCALL, uint32_t, Sfx_GetLength, (uint32_t handle)) {
    int32_t idx = (int32_t)CALL(Sfx_GetIndex, handle);
    if (idx < 0) return 0;
    return *(uint32_t *)(Sfx_Lengths + (uint32_t)idx * 4);
}

/* an entry is valid when it points at an object whose first dword is the effect tag */
GAME_FN(0x5c0a20, CDECLCALL, uint32_t, Sfx_IsEntryValid, (uint32_t *handle)) {
    uint32_t *obj = (uint32_t *)*handle;
    if (obj == NULL) return 0;
    return ((uint32_t)obj & 0xffffff00) | (uint32_t)(*obj == SFX_TAG);
}

/* 1 in the low byte when the effect's sound is not playing, 0 when it is or the handle is bad;
 * the rest of the sound's return value is kept */
GAME_FN(0x5c0a40, CDECLCALL, uint32_t, Sfx_IsStopped, (uint32_t handle)) {
    int32_t idx = (int32_t)CALL(Sfx_GetIndex, handle);
    if (idx < 0) return (uint32_t)idx & ~0xff;
    uint32_t off = (uint32_t)idx * 0x18;
    uint32_t base = Sfx_Entries;
    uint32_t *sound = (uint32_t *)FIELD(uint32_t, base + off, 4);
    uint32_t playing = VCALL(sound, SOUND_IS_PLAYING);
    if ((playing & 0xff) != 0) return playing & ~0xff;
    return (playing & ~0xff) | 1;
}

/* Schedules a fade for a sound entry: ticks left at +0x10, per-tick volume step at +0x14; a sound at or below -5000 is stopped instead. */
GAME_FN(0x5c0a90, CDECLCALL, uint8_t, Sfx_StartFade, (uint32_t *slot, int32_t *steps)) {
    uint32_t fade = *slot;
    int32_t n = *steps;
    if (fade == 0) {
        return 0;
    }

    Sound *sound = FIELD(Sound *, fade, 4);
    uint8_t playing = (uint8_t)VCALL(sound, SOUND_IS_PLAYING);
    if (playing != 0) {
        uint32_t left = FIELD(uint32_t, fade, 0x10);
        if (left == 0 || left >= (uint32_t)n + 1u) {
            if (n < 5) {
                n = 5;
            }
            sound = FIELD(Sound *, fade, 4);  /* read again, the call may have changed it */
            int32_t volume = (int32_t)VCALL(sound, SOUND_GET_VOLUME);
            if (volume > -5000) {
                FIELD(uint32_t, fade, 0x10) = (uint32_t)(n + 1);
                FIELD(int32_t, fade, 0x14) = (-5000 - volume) / n;
                return 1;
            }
            uint32_t local = fade;
            CALL(Sfx_StopEntry, &local);
        }
    }
    return 1;
}

/* Stops the sound and drops its fade. */
GAME_FN(0x5c0b10, CDECLCALL, uint8_t, Sfx_StopEntry, (uint32_t **slot)) {
    uint32_t *entry = *slot;
    if (!entry) {
        return 0;
    }
    Sound *sound = (Sound *)entry[1];
    uint32_t busy = VCALL(sound, SOUND_FADE_OUT);
    uint32_t *fading = entry;
    CALL(Sfx_ClearTimers, &fading);
    return !busy;
}

/* Builds the sound-effect table: counts the name list at Sfx_Table, allocates and fills the
 * per-sound arrays, and frees everything again (returning 0) when any step fails */
GAME_FN(0x5c0b60, CDECLCALL, uint32_t, Sfx_LoadAll, (void)) {
    int32_t count = 0;
    int32_t i;
    uint32_t bank;
    uint32_t load_list;
    uint32_t paths;
    uint32_t entries;
    uint32_t lengths;
    uint32_t *out;
    uint32_t *list;

    if (Sfx_Table[0] != 0) {
        uint32_t name_addr = ADDR(Sfx_Table);
        uint32_t next_name;
        do {
            next_name = *(uint32_t *)(name_addr + 0x10);
            name_addr += 0x10;
            count++;
        } while (next_name != 0);
    }
    Sfx_Count = count;
    if (count == 0) {
        CALL(Sfx_FreeAll);
        return 0;
    }

    bank = CALL(Mem_Alloc, 0x6c);
    if (bank != 0) {
        bank = CALL(SoundList_Construct, bank);
    }
    Sfx_Bank = bank;
    if (bank == 0) {
        CALL(Sfx_FreeAll);
        return 0;
    }

    load_list = CALL(Mem_Alloc, (uint32_t)(count * 8 + 8));
    Sfx_LoadList = load_list;
    out = (uint32_t *)load_list;
    if (load_list == 0) {
        CALL(Sfx_FreeAll);
        return 0;
    }

    paths = CALL(Mem_Alloc, (uint32_t)count << 8);
    Sfx_Paths = paths;
    if (paths == 0) {
        CALL(Sfx_FreeAll);
        return 0;
    }

    i = 0;
    if (count > 0) {
        do {
            uint32_t path = (uint32_t)i * 0x100 + Sfx_Paths;
            uint32_t folder = Sfx_Folder;
            uint32_t name = *(uint32_t *)(ADDR(Sfx_Table) + (uint32_t)i * 0x10);
            WIN32_CDECL(wsprintfA, path, STR(0x5f0a0c, "%s%s"), folder, name);
            out[1] = 0x10;
            out[0] = (uint32_t)i * 0x100 + Sfx_Paths;
            out += 2;
            i++;
        } while (i < count);
    }
    out[0] = 0;

    /* SoundList_SetEntries (vtable slot ASSETLIST_SET_ENTRIES) */
    list = (uint32_t *)Sfx_Bank;
    CALL_THIS(((uint32_t *)*list)[1], list, Sfx_LoadList);

    entries = CALL(Mem_Alloc, (uint32_t)(count * 0x18));
    Sfx_Entries = entries;
    if (entries == 0) {
        CALL(Sfx_FreeAll);
        return 0;
    }

    i = 0;
    if (count > 0) {
        do {
            uint32_t *entry;
            void *timers;
            list = (uint32_t *)Sfx_Bank;
            if (CALL_THIS(((uint32_t *)*list)[2], list, (uint32_t)i, 0xffffffffu) != 0) {
                CALL(Sfx_FreeAll);
                return 0;
            }
            entry = (uint32_t *)(Sfx_Entries + (uint32_t)i * 0x18);
            entry[0] = 0x57331001;
            entry[1] = CALL(SoundList_Get, Sfx_Bank, (uint32_t)i);
            timers = entry;
            entry[2] = *(uint32_t *)(ADDR(Sfx_Table) + (uint32_t)i * 0x10 + 8);
            CALL(Sfx_ClearTimers, &timers);
            i++;
        } while (i < count);
    }

    lengths = CALL(Mem_Alloc, (uint32_t)count * 4);
    Sfx_Lengths = lengths;
    if (lengths == 0) {
        CALL(Sfx_FreeAll);
        return 0;
    }

    i = 0;
    if (count > 0) {
        do {
            uint32_t ok = CALL(Sfx_ReadLength, &i);
            if ((ok & 0xff) == 0) {
                CALL(Sfx_FreeAll);
                return 0;
            }
            i++;
        } while (i < count);
    }
    return 1;
}

/* shutdown/cleanup of global resource block at Sfx_Bank..Sfx_Lengths; always returns 1 */
GAME_FN(0x5c0e00, CDECLCALL, uint32_t, Sfx_FreeAll, (void)) {
    void *entry;
    if (Sfx_Entries != 0) {
        int32_t count = 0;
        int32_t offset = 0;
        if ((int32_t)CALL(Sfx_GetCount) > 0) {
            do {
                entry = (void *)(offset + Sfx_Entries);
                CALL(Sfx_ClearTimers, &entry);
                count++;
                offset += 0x18;
            } while (count < (int32_t)CALL(Sfx_GetCount));
        }
    }
    if (Sfx_Lengths != 0) {
        CALL(Mem_Free, Sfx_Lengths);
        Sfx_Lengths = 0;
    }
    if (Sfx_Bank != 0) {
        SoundList *bank = (SoundList *)(uintptr_t)Sfx_Bank;
        VCALL(bank, SOUND_FADE_OUT, 0x7fffffff);
    }
    if (Sfx_LoadList != 0) {
        CALL(Mem_Free, Sfx_LoadList);
        Sfx_LoadList = 0;
    }
    if (Sfx_Bank != 0) {
        SoundList *bank = (SoundList *)(uintptr_t)Sfx_Bank;
        VCALL(bank, ASSETLIST_DELETE, 1);
        Sfx_Bank = 0;
    }
    if (Sfx_Entries != 0) {
        CALL(Mem_Free, Sfx_Entries);
        Sfx_Entries = 0;
    }
    if (Sfx_Paths != 0) {
        CALL(Mem_Free, Sfx_Paths);
        Sfx_Paths = 0;
    }
    return 1;
}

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

/* Decode a handle: returns its index if the type nibble is 1 and index is below the global count, else -1 */
GAME_FN(0x5c0f00, CDECLCALL, uint32_t, Sfx_GetIndex, (uint32_t *handle)) {
    uint32_t value = *handle;
    if ((value & AUDIO_KIND_MASK) != AUDIO_EFFECT) {
        return 0xffffffff;
    }
    int32_t index = (int32_t)(value & 0xfff);
    if (index >= (int32_t)CALL(Sfx_GetCount)) {
        return 0xffffffff;
    }
    return (uint32_t)index;
}

/* 0 to 127 becomes -10000 to 0, in hundredths of a decibel. */
GAME_FN(0x5c0f40, CDECLCALL, int32_t, Audio_VolumeToDecibels, (int32_t *volume)) {
    int32_t value = *volume;
    if (value > 127 || value < 0) {
        return 0;
    }
    return (value * 10000) / 127 - 10000;
}

/* Works out how long a sound file is, in thousandths of a second, from its header */
GAME_FN(0x5c0f80, CDECLCALL, uint8_t, Sfx_ReadLength, (uint32_t *sound))
{
    GameFile file;
    CALL(GameFile_Construct, &file);
    const char *from = ((const char **)(uintptr_t)Sfx_LoadList)[*sound * 2];
    String name;
    name.alloc = (uint8_t)(uintptr_t)sound;
    String_Reset(&name);
    int text_length = 0;
    while (from[text_length]) text_length++;
    if ((uint8_t)CALL(String_Reserve, &name, text_length, 1)) {
        __builtin_memcpy(name.text, from, text_length);
        name.length = text_length;
        name.text[text_length] = 0;
    }
    uint32_t failed = CALL(GameFile_LoadInSearchPaths, &file, &name);
    Text_Release(name.text);
    guest_shift(16);
    const uint32_t *chunk;
    if (failed || *(chunk = (const uint32_t *)CALL(GameFile_GetData, &file)) != 0x46464952) {   /* RIFF */
        CALL(GameFile_Destruct, &file);
        return 0;
    }
    chunk += 3;   /* past "RIFF", its size and "WAVE" */
    while (*chunk != 0x20746d66)   /* fmt */
        chunk = (const uint32_t *)((const uint8_t *)chunk + chunk[1] + 8);
    int rate = chunk[4];
    while (*chunk != 0x61746164)   /* data */
        chunk = (const uint32_t *)((const uint8_t *)chunk + chunk[1] + 8);
    ((uint32_t *)Sfx_Lengths)[*sound] = (int32_t)(int64_t)((x87)(int)chunk[1] / rate * Sfx_LengthScale);
    CALL(GameFile_Destruct, &file);
    return 1;
}

GAME_EMPTY_INIT(0x5c1150, Sfx_StaticInit3)
